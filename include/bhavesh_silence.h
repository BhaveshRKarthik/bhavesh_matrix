#pragma once

#include <bhavesh_basic.h>
#include <type_traits>

#ifndef BHAVESH_CXX11
#error "bhavesh_silence.h needs atleast C++11 support"
#endif

BHAVESH_BEGIN_DEFAULT_NAMESPACE(v0_0) {

    BHAVESH_BEGIN_DETAIL(silence) {
        enum silence_t : unsigned char {
            silence_none,
            silence_less,
            silence_more,
            silence_both
        };
    }
    BHAVESH_END_DETAIL(silence)

    using BHAVESH_DETAIL(silence)::silence_t;



    template<silence_t _sSil>
    using silence = std::integral_constant<silence_t, _sSil>;

    constexpr auto silence_none = silence<silence_t::silence_none>{};
    constexpr auto silence_less = silence<silence_t::silence_less>{};
    constexpr auto silence_more = silence<silence_t::silence_more>{};
    constexpr auto silence_both = silence<silence_t::silence_both>{};



    template<typename _tIsSilence>
    struct is_silence_type : std::false_type {};

    template<silence_t _sSil>
    struct is_silence_type<silence<_sSil>> : std::true_type {};

#ifdef BHAVESH_CXX14
    template<typename _tIsSilence>
    constexpr bool is_silence_type_v = is_silence_type<_tIsSilence>::value;
#endif

#ifdef BHAVESH_CXX20
    template<typename _tIsSilence>
    concept silence_type = is_silence_type_v<_tIsSilence>;
#endif



    template<typename _tSil, typename _tSilCheck,
             typename = typename std::enable_if<is_silence_type<_tSil>::value && is_silence_type<_tSilCheck>::value>::type>
    struct is_silenced : std::integral_constant<bool, (_tSil::value & _tSilCheck::value) == _tSilCheck::value> {};

#ifdef BHAVESH_CXX14
    template<typename _tSil, typename _tSilCheck>
    constexpr bool is_silenced_v = is_silenced<_tSil, _tSilCheck>::value;
#endif

#ifdef BHAVESH_CXX20
    template<typename _tSil, typename _tSilCheck>
    concept silenced = silence_type<_tSil> && silence_type<_tSilCheck> && is_silenced_v<_tSil, _tSilCheck>;
#endif
}
BHAVESH_END_DEFAULT_NAMESPACE(v0_0)