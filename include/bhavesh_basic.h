#pragma once

#ifdef _MSC_VER
#define BHAVESH_CXX_VER _MSVC_LANG
#define BHAVESH_MSVC
#define BHAVESH_MSVC_DISABLE_WARNINGS_LIST 4514 4702 4710 4711
#else
#define BHAVESH_CXX_VER __cplusplus
#endif



#if BHAVESH_CXX_VER >= 202302L
#define BHAVESH_CXX23
#define BHAVESH_IF_CXX23(...) __VA_ARGS__
#define BHAVESH_CXX23_CONSTEXPR constexpr
#else
#define BHAVESH_IF_CXX23(...)
#define BHAVESH_CXX23_CONSTEXPR
#endif

#if BHAVESH_CXX_VER >= 202002L
#define BHAVESH_CXX20
#define BHAVESH_IF_CXX20(...) __VA_ARGS__
#define BHAVESH_CXX20_CONSTEXPR constexpr
#else
#define BHAVESH_IF_CXX20(...)
#define BHAVESH_CXX20_CONSTEXPR
#endif

#if BHAVESH_CXX_VER >= 201703L
#define BHAVESH_CXX17
#define BHAVESH_IF_CXX17(...) __VA_ARGS__
#define BHAVESH_CXX17_CONSTEXPR constexpr
#else
#define BHAVESH_IF_CXX17(...)
#define BHAVESH_CXX17_CONSTEXPR
#endif

#if BHAVESH_CXX_VER >= 201402L
#define BHAVESH_CXX14
#endif

#if BHAVESH_CXX_VER >= 201103L
#define BHAVESH_CXX11
#endif



#ifndef BHAVESH_DEBUG
#ifndef NDEBUG
#define BHAVESH_DEBUG true
#else
#define BHAVESH_DEBUG false
#endif
#endif



// condition for 0/false
#if -(BHAVESH_DEBUG) - 1 == -1
#undef BHAVESH_DEBUG
#define BHAVESH_DEBUG false

//condition for non-zero or empty
#else
#undef BHAVESH_DEBUG
#define BHAVESH_DEBUG true

#endif


#if BHAVESH_DEBUG
#define BHAVESH_IF_DEBUG(...) __VA_ARGS__
#define BHAVESH_IF_NOT_DEBUG(...)
#define BHAVESH_CHOOSE_DEBUG(IF_DEBUG, IF_NOT_DEBUG) IF_DEBUG
#else
#define BHAVESH_IF_DEBUG(...)
#define BHAVESH_IF_NOT_DEBUG(...) __VA_ARGS__
#define BHAVESH_CHOOSE_DEBUG(IF_DEBUG, IF_NOT_DEBUG) IF_NOT_DEBUG
#endif



#define BHAVESH_BEGIN_DEFAULT_NAMESPACE(ver) namespace bhavesh { inline namespace ver
#define BHAVESH_END_DEFAULT_NAMESPACE(ver) }

#define BHAVESH_BEGIN_NAMESPACE(ver) namespace bhavesh { namespace ver
#define BHAVESH_END_NAMESPACE(ver) }

#define BHAVESH_BEGIN_DETAIL(ns) namespace detail { namespace ns
#define BHAVESH_END_DETAIL(ns) }
#define BHAVESH_DETAIL(ns) detail::ns
