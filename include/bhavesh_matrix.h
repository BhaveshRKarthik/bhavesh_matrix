#pragma once

#include <bhavesh_basic.h>
#include <bhavesh_silence.h>

#ifdef BHAVESH_MSVC
#pragma warning(push)
#pragma warning(disable : BHAVESH_MSVC_DISABLE_WARNINGS_LIST)
#endif

#ifndef BHAVESH_CXX14
// std::is_final
#error "bhavesh_matrix.h needs atleast C++14 support"
#endif

#include <memory>
#include <stdexcept>
#include <type_traits>

BHAVESH_BEGIN_DEFAULT_NAMESPACE(v0_0) {

    BHAVESH_BEGIN_DETAIL(matrix) {

        // template metafunction helpers

        // std::bool_constant
        template<bool _bBool>
        using _tBoolConstant = std::integral_constant<bool, _bBool>;

        // clang-format off

#ifndef BHAVESH_CXX20
        template<typename... _tTys>
        struct _tVoidify {
            using type = void;
        };

         // std::void_t
        template<typename... _tTys>
        using _tVoid = typename _tVoidify<_tTys...>::type;

        // boolean-testable
        template<typename _tBool, typename = void>
        struct _tBooleanTestable : std::false_type {};

        template<typename _tBool>
        struct _tBooleanTestable<_tBool, _tVoid<decltype(!std::declval<_tBool>())>>
            : _tBoolConstant<std::is_convertible<_tBool, bool>::value && std::is_convertible<decltype(!std::declval<_tBool>()), bool>::value> {};

        // std::remove_cv_ref_t
        template<typename _tT>
        using _tRemove_cv_ref_t = std::remove_cv_t<std::remove_reference_t<_tT>>;

        template<typename _tT1, typename _tT2>
        using _tEqType  = decltype(std::declval<const _tRemove_cv_ref_t<_tT1>&>() == std::declval<const _tRemove_cv_ref_t<_tT2>&>());

        template<typename _tT1, typename _tT2>
        using _tNeqType = decltype(std::declval<const _tRemove_cv_ref_t<_tT1>&>() != std::declval<const _tRemove_cv_ref_t<_tT2>&>());
        
        template<typename _tT1, typename _tT2>
        using _tSubType = decltype(std::declval<const _tRemove_cv_ref_t<_tT1>&>() -  std::declval<const _tRemove_cv_ref_t<_tT2>&>());

        // std::sentinel_for
        template<typename _tSen, typename _tIter, typename = void>
        struct _tSentinelFor : std::false_type {};

        template<typename _tSen, typename _tIter>
        struct _tSentinelFor<
            _tSen, _tIter, _tVoid<typename std::iterator_traits<_tRemove_cv_ref_t<_tIter>>::iterator_category, 
            _tEqType<_tIter, _tSen>, _tNeqType<_tIter, _tSen>, _tEqType<_tSen, _tIter>, _tNeqType<_tSen, _tIter>>
        > : _tBoolConstant<_tBooleanTestable<_tEqType<_tIter, _tSen>>::value && _tBooleanTestable<_tNeqType<_tIter, _tSen>>::value &&
                           _tBooleanTestable<_tEqType<_tSen, _tIter>>::value && _tBooleanTestable<_tNeqType<_tSen, _tIter>>::value &&
                           std::is_base_of<std::input_iterator_tag, typename std::iterator_traits<_tRemove_cv_ref_t<_tIter>>::iterator_category>::value> {};

        // std::sized_sentinel_for
        template<typename _tSen, typename _tIter, typename = void>
        struct _tSizedSentinelFor : std::false_type {};

        // std::iter_difference_t for input_iterator's
        template<typename _tIter>
        using _tIterDiffType = typename std::iterator_traits<_tRemove_cv_ref_t<_tIter>>::difference_type;
        
        template<typename _tSen, typename _tIter>
        struct _tSizedSentinelFor<
            _tSen, _tIter,
            _tVoid<std::enable_if_t<_tSentinelFor<_tIter, _tSen>::value>, _tSubType<_tIter, _tSen>, _tSubType<_tSen, _tIter>>
        > : _tBoolConstant<std::is_same<_tSubType<_tIter, _tSen>, _tIterDiffType<_tIter>>::value &&
                           std::is_same<_tSubType<_tSen, _tIter>, _tIterDiffType<_tIter>>::value > {
            using difference_type = _tIterDiffType<_tIter>;
        };

        template<typename _tIter, typename _tSen>
        typename _tSizedSentinelFor<_tSen, _tIter>::difference_type _szGetSize(_tIter&& iter, _tSen&& sen) {
            return sen - iter;
        }

        template<typename _tIter>
        using _tIterValueType = typename std::iterator_traits<_tRemove_cv_ref_t<_tIter>>::value_type;

#else
        template<typename _tSen, typename _tIter>
        struct _tSentinelFor : std::bool_constant<std::sentinel_for<std::remove_cvref_t<_tSen>, std::remove_cvref_t<_tIter>> 
                                               && std::input_iterator<std::remove_cvref_t<_tIter>>> {};

        template<typename _tSen, typename _tIter>
        struct _tSizedSentinelFor : std::bool_constant<std::sized_sentinel_for<std::remove_cvref_t<_tSen>, std::remove_cvref_t<_tIter>>> {};

        template<typename _tIter, typename _tSen> requires _tSizedSentinelFor<_tIter, _tSen>::value
        auto _szGetSize(_tIter&& iter, _tSen&& sen) {
            return std::ranges::distance(iter, sen);
        }
#endif
        // clang-format on

        template<typename _tTy, typename _tAlloc, typename _tArg>
        struct _tEmplaceConstructible
            : _tBoolConstant<(!std::uses_allocator<_tTy, _tAlloc>::value && std::is_constructible<_tTy, _tArg>::value) ||
                             (std::uses_allocator<_tTy, _tAlloc>::value &&
                              (std::is_constructible<_tTy, std::allocator_arg_t, _tAlloc, _tArg>::value || std::is_constructible<_tTy, _tArg, _tAlloc>::value))> {};

        template<typename _tAlloc, typename _tIter>
        struct _tIsMatrixRange : _tEmplaceConstructible<typename std::allocator_traits<_tAlloc>::value_type, _tAlloc, typename std::iterator_traits<_tIter>::reference> {
        };

#ifdef BHAVESH_CXX20
        template<typename _tAlloc, typename _tIter>
        concept _cIsMatrixRangeOfRange = std::input_iterator<_tIter> && _tIsMatrixRange<_tAlloc, std::ranges::iterator_t<std::iter_reference_t<_tIter>>>::value &&
                                         _tSentinelFor<std::ranges::sentinel_t<std::iter_reference_t<_tIter>>,
                                                       std::ranges::iterator_t<std::iter_reference_t<_tIter>>>::value;

#endif
        // construction guards

        template<typename _tAlloc>
        class _tCtorGuard {
        private:
            using _tAlTr = std::allocator_traits<_tAlloc>;

        public:
            using allocator_type  = typename _tAlTr::allocator_type;
            using size_type       = typename _tAlTr::size_type;
            using difference_type = typename _tAlTr::difference_type;
            using pointer         = typename _tAlTr::pointer;

        private:
            allocator_type& _m_aAlloc;
            const size_type _m_zMN;
            const pointer _m_pBegin;
            pointer _m_pNext;

        private:
            pointer _fAllocate() {
                if (_m_zMN) {
                    return _tAlTr::allocate(_m_aAlloc, _m_zMN);
                } else {
                    return nullptr;
                }
            }

        public:
            BHAVESH_CXX20_CONSTEXPR _tCtorGuard(_tAlloc& _aAlloc, const size_type& _zM, const size_type& _zN)
                : _m_aAlloc(_aAlloc), _m_zMN(_zM * _zN), _m_pBegin(_fAllocate()), _m_pNext(_m_pBegin) {};

            BHAVESH_CXX20_CONSTEXPR ~_tCtorGuard() {
                if (!_m_pNext) BHAVESH_IF_CXX20([[likely]]) return;
                while (_m_pNext != _m_pBegin) {
                    --_m_pNext;
                    _tAlTr::destroy(_m_aAlloc, _m_pNext);
                }
                _tAlTr::deallocate(_m_aAlloc, _m_pBegin, _m_zMN);
            }

            _tCtorGuard(const _tCtorGuard&)            = delete;
            _tCtorGuard(_tCtorGuard&&)                 = delete;
            _tCtorGuard& operator=(const _tCtorGuard&) = delete;
            _tCtorGuard& operator=(_tCtorGuard&&)      = delete;

            BHAVESH_CXX20_CONSTEXPR pointer release() {
                _m_pNext = nullptr;
                return _m_pBegin;
            }
            template<typename... _tTys>
            BHAVESH_CXX20_CONSTEXPR void emplace(_tTys... _vVals) {
                _tAlTr::construct(_m_aAlloc, _m_pNext, std::forward<_tTys>(_vVals)...);
                ++_m_pNext;
            }
        };

        template<typename _tAlloc>
        class _tTransposeCtorGuard {
        private:
            using _tAlTr = std::allocator_traits<_tAlloc>;

        public:
            using allocator_type  = typename _tAlTr::allocator_type;
            using size_type       = typename _tAlTr::size_type;
            using difference_type = typename _tAlTr::difference_type;
            using pointer         = typename _tAlTr::pointer;

        private:
            allocator_type& _m_aAlloc;
            const difference_type _m_szMN;
            const difference_type _m_szMN_1;
            const difference_type _m_szN;
            const pointer _m_pBegin;
            const pointer _m_pEnd;
            pointer _m_pNext;

        private:
            pointer _fAllocate() {
                if (_m_szMN) {
                    return _tAlTr::allocate(_m_aAlloc, static_cast<size_type>(_m_szMN));
                } else {
                    return nullptr;
                }
            }

        public:
            BHAVESH_CXX20_CONSTEXPR _tTransposeCtorGuard(allocator_type& _aAlloc, const size_type& _zM, const size_type& _zN)
                : _m_aAlloc(_aAlloc), _m_szMN(static_cast<difference_type>(_zM * _zN)), _m_szMN_1(_m_szMN - 1), _m_szN(_zN), _m_pBegin(_fAllocate()),
                  _m_pEnd(_m_pBegin + _m_szMN), _m_pNext(_m_pBegin) {};

            BHAVESH_CXX20_CONSTEXPR ~_tTransposeCtorGuard() {
                if (!_m_pNext) BHAVESH_IF_CXX20([[likely]]) return;
                while (_m_pNext != _m_pBegin) {
                    _m_pNext -= _m_szN;
                    if (_m_pNext < _m_pBegin) _m_pNext += _m_szMN_1;
                    _tAlTr::destroy(_m_aAlloc, _m_pNext);
                }
                _tAlTr::deallocate(_m_aAlloc, _m_pBegin, _m_szMN);
            }

            _tTransposeCtorGuard(const _tTransposeCtorGuard&)            = delete;
            _tTransposeCtorGuard(_tTransposeCtorGuard&&)                 = delete;
            _tTransposeCtorGuard& operator=(const _tTransposeCtorGuard&) = delete;
            _tTransposeCtorGuard& operator=(_tTransposeCtorGuard&&)      = delete;

            BHAVESH_CXX20_CONSTEXPR pointer release() {
                _m_pNext = nullptr;
                return _m_pBegin;
            }
            template<typename... _tTys>
            BHAVESH_CXX20_CONSTEXPR void emplace(_tTys... _vVals) {
                _tAlTr::construct(_m_aAlloc, _m_pNext, std::forward<_tTys>(_vVals)...);
                _m_pNext += _m_szN;
                if (_m_pNext >= _m_pEnd) {
                    _m_pNext -= _m_szMN_1;
                }
            }
        };
    }
    BHAVESH_END_DETAIL(matrix)

    // invalid size exception

    class invalid_size : public std::length_error {
        using _tBase = std::length_error;

    public:
        using _tBase::_tBase;
        invalid_size() = delete;

        [[noreturn]] static void throw_less(std::false_type /* not silenced*/) { throw invalid_size("Too few elements given to bhavesh::matrix"); }
        [[noreturn]] static void throw_more(std::false_type /* not silenced*/) { throw invalid_size("Too many elements given to bhavesh::matrix"); }
        static void throw_less(std::true_type /* silenced */) {}
        static void throw_more(std::true_type /* silenced */) {}
    };

    BHAVESH_BEGIN_DETAIL(matrix) {

        template<typename _tSize, typename _tSilence>
        BHAVESH_CXX20_CONSTEXPR static void check_size(const _tSize& _zExpected, const _tSize& _zActual, _tSilence) {
            if (_zActual < _zExpected) invalid_size::throw_less(is_silenced<_tSilence, bhavesh::silence<silence_less>>{});
            if (_zActual > _zExpected) invalid_size::throw_more(is_silenced<_tSilence, bhavesh::silence<silence_more>>{});
        }

        // helper to do EBO

        template<typename _tAlloc, bool = std::is_final<_tAlloc>::value>
        struct _tAllocWrapper {
        public:
            template<typename... _tTys>
            BHAVESH_CXX20_CONSTEXPR _tAllocWrapper(_tTys&&... _vVals) : _m_aAlloc(std::forward<_tTys>(_vVals)...) {}

            BHAVESH_CXX20_CONSTEXPR _tAlloc& allocator() { return _m_aAlloc; }
            BHAVESH_CXX20_CONSTEXPR const _tAlloc& allocator() const { return _m_aAlloc; }

        private:
            _tAlloc _m_aAlloc;
        };

        template<typename _tAlloc>
        struct _tAllocWrapper<_tAlloc, false> : private _tAlloc {
        public:
            template<typename... _tTys>
            BHAVESH_CXX20_CONSTEXPR _tAllocWrapper(_tTys&&... _vVals) : _tAlloc(std::forward<_tTys>(_vVals)...) {}

            BHAVESH_CXX20_CONSTEXPR _tAlloc& allocator() { return *this; }
            BHAVESH_CXX20_CONSTEXPR const _tAlloc& allocator() const { return *this; }
        };
    }
    BHAVESH_END_DETAIL(matrix)

    struct transpose_t {};
    constexpr transpose_t transpose{};

    BHAVESH_BEGIN_DETAIL(matrix) {

        // Actual place where `bhavesh::matrix`s data is stored

        template<typename _tAlloc>
        class _tMatrixData : private _tAllocWrapper<_tAlloc> {
        private:
            using _tAlTr = std::allocator_traits<_tAlloc>;
            using _tBase = _tAllocWrapper<_tAlloc>;

        public:
            using allocator_type  = typename _tAlTr::allocator_type;
            using value_type      = typename _tAlTr::value_type;
            using size_type       = typename _tAlTr::size_type;
            using difference_type = typename _tAlTr::difference_type;
            using pointer         = typename _tAlTr::pointer;
            using const_pointer   = typename _tAlTr::const_pointer;

        private:
            constexpr static bool _bAllocIsAlwaysEqual = _tAlTr::is_always_equal::value;
            constexpr static bool _bAllocPropCopy      = _tAlTr::propagate_on_container_copy_assignment::value;
            constexpr static bool _bAllocPropMove      = _tAlTr::propagate_on_container_move_assignment::value;

        public:
            // so that bhavesh::matrix can see it

            size_type _m_zM;
            size_type _m_zN;
            pointer _m_pBegin;
            using _tBase::allocator;

        public:
            BHAVESH_CXX20_CONSTEXPR _tMatrixData(const size_type& _zM, const size_type& _zN, const allocator_type& _aAlloc)
                : _tBase(_aAlloc), _m_zM(_zM), _m_zN(_zN), _m_pBegin(_ctorFillWith()) {}
            BHAVESH_CXX20_CONSTEXPR _tMatrixData(const size_type& _zM, const size_type& _zN, const value_type& _vVal, const allocator_type& _aAlloc)
                : _tBase(_aAlloc), _m_zM(_zM), _m_zN(_zN), _m_pBegin(_ctorFillWith(_vVal)) {}


            template<typename _tIter, typename _tSen, typename _tSil,
                     typename = std::enable_if_t<_tSentinelFor<_tSen, _tIter>::value && is_silence_type<_tSil>::value && _tIsMatrixRange<_tAlloc, _tIter>::value>>
            BHAVESH_CXX20_CONSTEXPR _tMatrixData(const size_type& _zM, const size_type& _zN, _tIter&& _iIter, _tSen&& _sSen, _tSil, const allocator_type& _aAlloc)
                : _tBase(_aAlloc), _m_zM(_zM), _m_zN(_zN), _m_pBegin(_ctorTakeFromRange<_tCtorGuard>(std::forward<_tIter>(_iIter), std::forward<_tSen>(_sSen), _tSil{})) {
            }

            template<typename _tIter, typename _tSen, typename _tSil,
                     typename = std::enable_if_t<_tSentinelFor<_tSen, _tIter>::value && is_silence_type<_tSil> && _tIsMatrixRange<_tAlloc, _tIter>::value>>
            BHAVESH_CXX20_CONSTEXPR _tMatrixData(const size_type& _zM, const size_type& _zN, _tIter&& _iIter, _tSen&& _sSen, _tSil, transpose_t,
                                                 const allocator_type& _aAlloc)
                : _tBase(_aAlloc), _m_zM(_zM), _m_zN(_zN),
                  _m_pBegin(_ctorTakeFromRange<_tTransposeCtorGuard>(std::forward<_tIter>(_iIter), std::forward<_tSen>(_sSen), _tSil{})) {}


            BHAVESH_CXX20_CONSTEXPR ~_tMatrixData() noexcept { _fDestroy(); }


            BHAVESH_CXX20_CONSTEXPR _tMatrixData(const _tMatrixData& _mdOther)
                : _tBase(_tAlTr::select_on_container_copy_construction(_mdOther.allocator())), _m_zM(_mdOther._m_zM), _m_zN(_mdOther._m_zN),
                  _m_pBegin(_ctorMakeCopy<_tCtorGuard>(_mdOther.data())) {}

            template<typename _tAlloc2>
            BHAVESH_CXX20_CONSTEXPR _tMatrixData(const _tMatrixData<_tAlloc2>& _mdOther, const allocator_type& _aAlloc)
                : _tBase(_aAlloc), _m_zM(_mdOther._m_zM), _m_zN(_mdOther._m_zN), _m_pBegin(_ctorMakeCopy<_tCtorGuard>(_mdOther.data())) {}


            BHAVESH_CXX20_CONSTEXPR _tMatrixData(_tMatrixData&& _mdOther) noexcept(std::is_nothrow_move_constructible<_tAlloc>::value)
                : _tBase(std::move(_mdOther.allocator())), _m_zM(_mdOther._m_zM), _m_zN(_mdOther._m_zN), _m_pBegin(std::exchange(_mdOther._m_pBegin, nullptr)) {}

            BHAVESH_CXX20_CONSTEXPR _tMatrixData(_tMatrixData&& _mdOther, const allocator_type& _aAlloc) noexcept(std::is_nothrow_move_constructible<_tAlloc>::value)
                : _tBase(_aAlloc), _m_zM(_mdOther._m_zM), _m_zN(_mdOther._m_zN), _m_pBegin(_ctorSteal(_mdOther)) {}

            template<typename _tAlloc2>
            BHAVESH_CXX20_CONSTEXPR _tMatrixData(_tMatrixData<_tAlloc2>&& _mdOther, const allocator_type& _aAlloc)
                : _tBase(_aAlloc), _m_zM(_mdOther._m_zM), _m_zN(_mdOther._m_zN), _m_pBegin(_ctorMakeCopy<_tCtorGuard>(std::move(_mdOther)._fPointer())) {}

            _tMatrixData& operator=(const _tMatrixData&) = delete;
            _tMatrixData& operator=(_tMatrixData&&)      = delete;

            BHAVESH_CXX20_CONSTEXPR void assign(const _tMatrixData& _mdOther) {
                if (&_mdOther == this) return;

                if (_fIsEfficientCopy(_mdOther, _tBoolConstant<(_bAllocIsAlwaysEqual || !_bAllocPropCopy)>{})) {
                    _fPropAlloc(_mdOther.allocator(), _tBoolConstant<_bAllocPropCopy>{});
                    _m_zM = _mdOther._m_zM;
                    _m_zN = _mdOther._m_zN;
                    const size_type _zMax = size();
                    for (size_type _zI = size_type(0); _zI != _zMax; ++_zI) {
                        _m_pBegin[_zI] = _mdOther._m_pBegin[_zI];
                    }
                } else {
                    _fDestroy();
                    _fPropAlloc(_mdOther.allocator(), _tBoolConstant<_bAllocPropCopy>{});
                    _m_zM     = _mdOther._m_zM;
                    _m_zN     = _mdOther._m_zN;
                    _m_pBegin = _ctorMakeCopy<_tCtorGuard>(_mdOther.data());
                }
            }

            BHAVESH_CXX20_CONSTEXPR void assign(_tMatrixData&& _mdOther) {
                if (&_mdOther == this) return;

                _fDestroy();
                _fPropAlloc(std::move(_mdOther.allocator()), _tBoolConstant<_bAllocPropMove>{});
                _m_zM = _mdOther._m_zM;
                _m_zN = _mdOther._m_zN;

                if (_fIsEfficientMove(_mdOther, _tBoolConstant<(_bAllocIsAlwaysEqual || _bAllocPropMove)>{})) {
                    _m_pBegin = std::exchange(_mdOther._m_pBegin, nullptr);
                } else {
                    /* have to make a copy but move elements */
                    _m_pBegin = _ctorMakeCopy<_tCtorGuard>(std::move(_mdOther)._fPointer());
                    _mdOther._fDestroy();
                }
            }

            template<typename _tAlloc2>
            BHAVESH_CXX20_CONSTEXPR void assign(const _tMatrixData<_tAlloc2>& _mdOther) {
                _asgnCopyMove<_tCtorGuard>(_mdOther);
            }

            template<typename _tAlloc2>
            BHAVESH_CXX20_CONSTEXPR void assign(_tMatrixData<_tAlloc2>&& _mdOther) {
                _asgnCopyMove<_tCtorGuard>(std::move(_mdOther));
            }

            template<typename _tAlloc2>
            BHAVESH_CXX20_CONSTEXPR void assign(const _tMatrixData<_tAlloc2>& _mdOther, transpose_t) {
                _asgnCopyMove<_tTransposeCtorGuard>(_mdOther);
            }

            template<typename _tAlloc2>
            BHAVESH_CXX20_CONSTEXPR void assign(_tMatrixData<_tAlloc2>&& _mdOther, transpose_t) {
                _asgnCopyMove<_tTransposeCtorGuard>(std::move(_mdOther));
            }

        private:
            BHAVESH_CXX20_CONSTEXPR void _fDestroy() noexcept /* if this throws: its a very bad time to exist */ {
                if (!_m_pBegin) return;

                for (pointer _pNext = _m_pBegin + ssize(); _pNext != _m_pBegin;) {
                    --_pNext;
                    _tAlTr::destroy(allocator(), _pNext);
                }
                _tAlTr::deallocate(allocator(), _m_pBegin, size());
                _m_pBegin = nullptr;
            }

            template<typename... _tTys>
            BHAVESH_CXX20_CONSTEXPR pointer _ctorFillWith(_tTys&&... _vVals) {
                _tCtorGuard<_tAlloc> _gGuard{ allocator(), _m_zM, _m_zN };
                for (size_type _zI = size(); _zI; --_zI) {
                    _gGuard.emplace(std::forward<_tTys>(_vVals)...);
                }
                return _gGuard.release();
            }

            template<template<typename> typename _tGuard, typename _tIter, typename _tSen, typename _tSil>
            BHAVESH_CXX20_CONSTEXPR pointer _ctorTakeFromRange(_tIter&& _iIter, _tSen&& _sSen, _tSil) {
                _tGuard<_tAlloc> _gGuard{ allocator(), _m_zM, _m_zN };
                _fTakeNFrom(_gGuard, size(), std::forward<_tIter>(_iIter), std::forward<_tSen>(_sSen), _tSil{}, _tSizedSentinelFor<_tIter, _tSen>{});
                return _gGuard.release();
            }

            template<template<typename> typename _tGuard, typename _tPointer>
            BHAVESH_CXX20_CONSTEXPR pointer _ctorMakeCopy(_tPointer _pBegin) {
                _tGuard<_tAlloc> _gGuard{ allocator(), _m_zM, _m_zN };
                for (size_type _zI = size(); _zI; (void)--_zI, (void)++_pBegin) {
                    _gGuard.emplace(*_pBegin);
                }
                return _gGuard.release();
            }

            BHAVESH_CXX20_CONSTEXPR pointer _ctorSteal(_tMatrixData& _mdOther) {
                if (_fIsEfficientMove(_mdOther, _tBoolConstant<_bAllocIsAlwaysEqual>{})) {
                    return std::exchange(_mdOther._m_pBegin, nullptr);
                } else {
                    /* have to "copy" over */
                    return _ctorMakeCopy<_tCtorGuard>(std::move(_mdOther)._fPointer());
                }
            }

            template<template<typename> typename _tGuard, typename _tMatrixDataLike>
            BHAVESH_CXX20_CONSTEXPR void _asgnCopyMove(_tMatrixDataLike&& _mdOther) {
                if (size() == _mdOther.size()) { // efficient version
                    _m_zM = static_cast<size_type>(_mdOther._m_zM);
                    _m_zN = static_cast<size_type>(_mdOther._m_zN);
                    const size_type _zMax = size();
                    for (size_type _zI = size_type(0); _zI != _zMax; ++_zI) {
                        _m_pBegin[_zI] = std::forward<_tMatrixDataLike>(_mdOther).get(_zI);
                    }
                } else {
                    _fDestroy();
                    _m_zM     = static_cast<size_type>(_mdOther._m_zM);
                    _m_zN     = static_cast<size_type>(_mdOther._m_zN);
                    _m_pBegin = _ctorMakeCopy<_tGuard>(std::forward<_tMatrixDataLike>(_mdOther)._fPointer());
                }
            }

        private:
            template<typename _tGuard, typename _tIter, typename _tSen, typename _tSil>
            BHAVESH_CXX20_CONSTEXPR void _fTakeNFrom(_tGuard& _gGuard, size_type _zNum, _tIter _iIter, _tSen&& _sSen, _tSil, std::true_type /* sized-sentinel-for */) {
                const size_type _zItSize = static_cast<size_type>(_szGetSize(_iIter, _sSen));
                check_size(_zNum, _zItSize, _tSil{});
                const size_type _zMax = (_zItSize > _zNum ? _zNum : _zItSize); // take the smaller
                for (size_type _zI = size_type(0); _zI != _zMax; (void)++_zI, (void)++_iIter) {
                    _gGuard.emplace(*_iIter);
                }
                _fEmplaceN(_gGuard, _zNum - _zMax, is_silenced<_tSil, bhavesh::silence<silence_less>>{});
            }

            template<typename _tGuard, typename _tIter, typename _tSen, typename _tSil>
            BHAVESH_CXX20_CONSTEXPR void _fTakeNFrom(_tGuard& _gGuard, size_type _zNum, _tIter _iIter, _tSen&& _sSen, _tSil, std::false_type /* !sized-sentinel-for */) {
                // we dont know when the iterator runs out beforehand
                for (;;) {
                    bool _bFilled    = !_zNum;
                    bool _bExhausted = (_iIter == _sSen);

                    if (_bFilled && _bExhausted) return;
                    if (_bFilled) {
                        invalid_size::throw_more(is_silenced<_tSil, bhavesh::silence<silence_more>>{});
                        return;
                    }
                    if (_bExhausted) {
                        invalid_size::throw_less(is_silenced<_tSil, bhavesh::silence<silence_less>>{});
                        _fEmplaceN(_gGuard, _zNum, is_silenced<_tSil, bhavesh::silence<silence_less>>{});
                        return;
                    }

                    _gGuard.emplace(*_iIter);
                    (void)--_zNum;
                    (void)++_iIter;
                }
            }

            template<typename _tGuard>
            BHAVESH_CXX20_CONSTEXPR void _fEmplaceN(_tGuard& _gGuard, size_type _zNum, std::true_type /* active */) {
                for (; _zNum; --_zNum) _gGuard.emplace();
            }

            template<typename _tGuard>
            BHAVESH_CXX20_CONSTEXPR void _fEmplaceN(_tGuard&, size_type, std::false_type /* inactive */) {}

            template<typename _tAlloc2>
            BHAVESH_CXX20_CONSTEXPR void _fPropAlloc(_tAlloc2&& _aAlloc2, std::true_type /* propagate */) {
                allocator() = std::forward<_tAlloc2>(_aAlloc2);
            }

            template<typename _tAlloc2>
            BHAVESH_CXX20_CONSTEXPR void _fPropAlloc(_tAlloc2&&, std::false_type /* !propagate */) {}

            BHAVESH_CXX20_CONSTEXPR bool _fIsEfficientCopy(const _tMatrixData& _mdOther, std::true_type /* always-equal || !propagate */) {
                return size() == _mdOther.size();
            }
            BHAVESH_CXX20_CONSTEXPR bool _fIsEfficientCopy(const _tMatrixData& _mdOther, std::false_type /* !(always-equal || !propagate)*/) {
                return (size() == _mdOther.size()) && (allocator() == _mdOther.allocator());
            }

            BHAVESH_CXX20_CONSTEXPR bool _fIsEfficientMove(const _tMatrixData& _mdOther, std::true_type /* always-equal || propagate */) { return true; }
            BHAVESH_CXX20_CONSTEXPR bool _fIsEfficientMove(const _tMatrixData& _mdOther, std::false_type /* !(always-equal || propagate) */) {
                return allocator() == _mdOther.allocator();
            }

        public:
            BHAVESH_CXX20_CONSTEXPR size_type size() const { return _m_zM * _m_zN; }
            BHAVESH_CXX20_CONSTEXPR difference_type ssize() const { return static_cast<difference_type>(size()); }

            BHAVESH_CXX20_CONSTEXPR pointer data() { return _m_pBegin; }
            BHAVESH_CXX20_CONSTEXPR const_pointer data() const { return static_cast<const_pointer>(_m_pBegin); }

        public:
            BHAVESH_CXX20_CONSTEXPR value_type& get(const size_type& _zIdx) & { return _m_pBegin[_zIdx]; }
            BHAVESH_CXX20_CONSTEXPR const value_type& get(const size_type& _zIdx) const& { return _m_pBegin[_zIdx]; }
            BHAVESH_CXX20_CONSTEXPR value_type&& get(const size_type& _zIdx) && { return std::move(_m_pBegin[_zIdx]); }
            BHAVESH_CXX20_CONSTEXPR const value_type&& get(const size_type& _zIdx) const&& { return std::move(_m_pBegin[_zIdx]); }

            BHAVESH_CXX20_CONSTEXPR pointer _fPointer() & { return _m_pBegin; }
            BHAVESH_CXX20_CONSTEXPR const_pointer _fPointer() const& { return _m_pBegin; }
            BHAVESH_CXX20_CONSTEXPR std::move_iterator<pointer> _fPointer() && { return std::move_iterator<pointer>{ _m_pBegin }; }
            BHAVESH_CXX20_CONSTEXPR std::move_iterator<const_pointer> _fPointer() const&& { return std::move_iterator<const_pointer>{ _m_pBegin }; }
        };
    }
    BHAVESH_END_DETAIL(matrix)


    template<typename _tTy, typename _tAlloc=std::allocator<_tTy>>
    class matrix {
    
    };


}
BHAVESH_END_DEFAULT_NAMESPACE(v0_0)

#ifdef BHAVESH_MSVC
#pragma warning(pop)
#endif