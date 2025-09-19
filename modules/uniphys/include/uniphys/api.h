//
// Created by nazarii on 9/17/25.
//

#pragma once

// ============================================================================
// Uniphys API export/import macros
// Usage:
//   - When BUILDING the shared lib:   define UNIPHYS_BUILD_SHARED
//   - When USING  the shared lib:     define UNIPHYS_USE_SHARED
//   - For static builds: define neither (default)
//
// Mark all public classes/functions with UNIPHYS_API.
// Optionally use UNIPHYS_CAPI for extern "C" exports.
// ============================================================================

// Compiler/Platform detection
#if defined(_WIN32) || defined(_WIN64)
  #define UNIPHYS_PLATFORM_WINDOWS 1
#else
  #define UNIPHYS_PLATFORM_WINDOWS 0
#endif

// Export / Import
#if UNIPHYS_PLATFORM_WINDOWS
  // Windows: nothing exported by default
  #if defined(UNIPHYS_BUILD_SHARED)
    #define UNIPHYS_API __declspec(dllexport)
  #elif defined(UNIPHYS_USE_SHARED)
    #define UNIPHYS_API __declspec(dllimport)
  #else
    // Static lib or internal build
    #define UNIPHYS_API
  #endif
  #define UNIPHYS_NO_EXPORT
#else
  // ELF (Linux, etc.)
  // Recommend: set(CMAKE_CXX_VISIBILITY_PRESET hidden) and set(CMAKE_VISIBILITY_INLINES_HIDDEN YES)
  #if defined(UNIPHYS_BUILD_SHARED)
    #define UNIPHYS_API __attribute__((visibility("default")))
  #else
    #define UNIPHYS_API
  #endif
  #define UNIPHYS_NO_EXPORT __attribute__((visibility("hidden")))
#endif

// C API helper (extern "C" with proper export)
#if defined(__cplusplus)
  #define UNIPHYS_CAPI extern "C" UNIPHYS_API
#else
  #define UNIPHYS_CAPI UNIPHYS_API
#endif

// Deprecated annotations (nice for evolving API)
#if defined(__cplusplus) && (__cplusplus >= 201402L)
  #define UNIPHYS_DEPRECATED(msg) [[deprecated(msg)]]
#elif defined(_MSC_VER)
  #define UNIPHYS_DEPRECATED(msg) __declspec(deprecated(msg))
#elif defined(__GNUC__) || defined(__clang__)
  #define UNIPHYS_DEPRECATED(msg) __attribute__((deprecated(msg)))
#else
  #define UNIPHYS_DEPRECATED(msg)
#endif

// Always-inline (use sparingly in headers)
#if defined(_MSC_VER)
  #define UNIPHYS_ALWAYS_INLINE __forceinline
#elif defined(__GNUC__) || defined(__clang__)
  #define UNIPHYS_ALWAYS_INLINE inline __attribute__((always_inline))
#else
  #define UNIPHYS_ALWAYS_INLINE inline
#endif

// Version macros (optional; set via -D or config header)
#ifndef UNIPHYS_VERSION_MAJOR
  #define UNIPHYS_VERSION_MAJOR 0
#endif
#ifndef UNIPHYS_VERSION_MINOR
  #define UNIPHYS_VERSION_MINOR 1
#endif
#ifndef UNIPHYS_VERSION_PATCH
  #define UNIPHYS_VERSION_PATCH 0
#endif
#define UNIPHYS_VERSION_ENCODE(M,m,p) (((M)*10000) + ((m)*100) + (p))
#define UNIPHYS_VERSION UNIPHYS_VERSION_ENCODE(UNIPHYS_VERSION_MAJOR, UNIPHYS_VERSION_MINOR, UNIPHYS_VERSION_PATCH)
