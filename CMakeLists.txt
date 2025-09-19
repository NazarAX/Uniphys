cmake_minimum_required(VERSION 3.22)

project(uniphys LANGUAGES CXX VERSION 0.1.0)


add_subdirectory(modules/uniphys)
add_subdirectory(apps/cli)
add_subdirectory(apps/viewer)


