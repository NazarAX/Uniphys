cmake_minimum_required(VERSION 3.23)

# If used standalone, define a project.
if(NOT DEFINED PROJECT_NAME)
    project(uniphys LANGUAGES CXX VERSION 0.1.0)
endif()

option(UNIPHYS_BUILD_SHARED "Build Uniphys core as a shared library (.so/.dll)" OFF)
option(UNIPHYS_INSTALL      "Install Uniphys headers and targets" ON)

# -------------------------
# Collect headers & sources
# -------------------------
file(GLOB UNIPHYS_CORE_PUBLIC_HEADERS
        "${CMAKE_CURRENT_SOURCE_DIR}/include/uniphys/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/uniphys/math/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/uniphys/io/*.h"
)

file(GLOB UNIPHYS_CORE_SOURCES
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/collision/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/dynamics/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/broadphase/*.cpp"
)

# -------------------------
# Library target
# -------------------------
if(UNIPHYS_CORE_SOURCES)  # Build real lib if we have .cpp files
    if(UNIPHYS_BUILD_SHARED)
        add_library(uniphys SHARED ${UNIPHYS_CORE_SOURCES})
        target_compile_definitions(uniphys PUBLIC UNIPHYS_BUILD_SHARED)
    else()
        add_library(uniphys STATIC ${UNIPHYS_CORE_SOURCES})
    endif()

    # Publish headers using a file set (requires CMake >= 3.23)
    target_sources(uniphys
            PUBLIC
            FILE_SET HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
            FILES     ${UNIPHYS_CORE_PUBLIC_HEADERS}
    )

else()  # Header-only fall-back
    add_library(uniphys INTERFACE)
    # Publish headers for consumers
    target_sources(uniphys
            INTERFACE
            FILE_SET HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
            FILES     ${UNIPHYS_CORE_PUBLIC_HEADERS}
    )
endif()

add_library(uniphys::core ALIAS uniphys)

# Language/visibility
target_compile_features(uniphys INTERFACE cxx_std_20)      # works for both normal & INTERFACE
if(NOT TARGET_PROPERTY STREQUAL "INTERFACE_LIBRARY")
    # These properties only apply to compiled targets, so guard if you want:
    set_target_properties(uniphys PROPERTIES
            CXX_VISIBILITY_PRESET hidden
            VISIBILITY_INLINES_HIDDEN YES
            POSITION_INDEPENDENT_CODE ON
    )
endif()

# Include dirs (fixes the "prefixed in the source directory" warning)
target_include_directories(uniphys
        INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

# Versioning for shared
if(UNIPHYS_BUILD_SHARED)
    set_target_properties(uniphys PROPERTIES
            VERSION   ${PROJECT_VERSION}
            SOVERSION 0
    )
    if(UNIX AND NOT APPLE)
        set_target_properties(uniphys PROPERTIES   # fixed target name
                BUILD_RPATH "\$ORIGIN"
                INSTALL_RPATH "\$ORIGIN/../lib"
        )
    endif()
endif()

# Public version macros
target_compile_definitions(uniphys INTERFACE
        UNIPHYS_VERSION_MAJOR=0
        UNIPHYS_VERSION_MINOR=1
        UNIPHYS_VERSION_PATCH=0
)

# -------------------------
# Install / export
# -------------------------
if(UNIPHYS_INSTALL)
    include(GNUInstallDirs)

    install(TARGETS uniphys
            EXPORT uniphysCoreTargets
            ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
            LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
            RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
            FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )

    install(EXPORT uniphysCoreTargets
            NAMESPACE uniphys::
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/uniphys
    )

    file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/uniphysConfig.cmake
            "include(\"\${CMAKE_CURRENT_LIST_DIR}/uniphysCoreTargets.cmake\")\n"
    )
    install(FILES
            ${CMAKE_CURRENT_BINARY_DIR}/uniphysConfig.cmake
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/uniphys
    )
endif()

# Summary
if(UNIPHYS_CORE_SOURCES)
    set(_libtype $<IF:$<BOOL:${UNIPHYS_BUILD_SHARED}>,SHARED,STATIC>)
else()
    set(_libtype "INTERFACE (header-only)")
endif()
message(STATUS "uniphys configured as ${_libtype}")
