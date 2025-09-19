cmake_minimum_required(VERSION 3.22)

# If this CMakeLists is used standalone, define a project.
# In a superbuild, the top-level project() will already exist.
if(NOT DEFINED PROJECT_NAME)
    project(uniphys_cli LANGUAGES CXX VERSION 0.1.0)
endif()


file(GLOB_RECURSE CLI_SOURCES
        CONFIGURE_DEPENDS   # ensures reconfigure when new files appear
        *.cpp *.c
)

file(GLOB_RECURSE CLI_HEADERS
        CONFIGURE_DEPENDS
        *.hpp *.h
)

add_executable(upx ${CLI_SOURCES} ${CLI_HEADERS})

target_link_libraries(upx PRIVATE uniphys::core)
target_compile_features(upx PRIVATE cxx_std_20)
