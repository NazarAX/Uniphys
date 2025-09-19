cmake_minimum_required(VERSION 3.23)

# If used standalone, define a project.
if(NOT DEFINED PROJECT_NAME)
    project(uniphys_viewer LANGUAGES CXX VERSION 0.1.0)
endif()

# ---- C++ standard & warnings -------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ---- Conan-provided deps -----------------------------------------------------
# These are provided by your root conanfile.txt via CMakeDeps/CMakeToolchain
find_package(glfw3  REQUIRED CONFIG)     # target: glfw
find_package(fmt     REQUIRED CONFIG)     # target: fmt::fmt
find_package(spdlog  REQUIRED CONFIG)     # target: spdlog::spdlog

# ---- GLAD via FetchContent (loader for modern OpenGL) ------------------------
include(FetchContent)
FetchContent_Declare(glad
        GIT_REPOSITORY https://github.com/Dav1dde/glad.git
        GIT_TAG        v0.1.36
)
FetchContent_MakeAvailable(glad)  # provides target: glad

# ---- Sources --------------------------------------------------------------
file(GLOB VIEWER_SOURCES
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
file(GLOB VIEWER_HEADERS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
)

# ---- Executable ---------------------------------------------------------------
add_executable(uni_viewer
        ${VIEWER_SOURCES}
        ${VIEWER_HEADERS}
)

target_compile_features(uni_viewer PRIVATE cxx_std_20)

# If your viewer needs headers in this dir:
target_include_directories(uni_viewer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Link deps: keep GL stuff PRIVATE so it doesn’t leak to consumers
target_link_libraries(uni_viewer
        PRIVATE
        glfw
        glad
        fmt::fmt
        spdlog::spdlog
)

# On macOS request a core profile; on Linux/Win you’ll set hints in code
if(APPLE)
    target_compile_definitions(uni_viewer PRIVATE GL_SILENCE_DEPRECATION)
endif()

# ---- Nice-to-have runtime define for assets path -----------------------------
# Use project-root/assets in Debug, ./assets when installed/run standalone
target_compile_definitions(uni_viewer PRIVATE
        UNI_ASSETS_DIR="$<IF:$<CONFIG:Debug>,${CMAKE_SOURCE_DIR}/assets,./assets>"
)

# ---- Install (optional) ------------------------------------------------------
include(GNUInstallDirs)
install(TARGETS uni_viewer RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
