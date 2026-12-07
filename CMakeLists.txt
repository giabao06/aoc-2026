cmake_minimum_required(VERSION 3.16)
project(aoc_2026 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)

file(GLOB AOC_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/day*/part*.cpp"
)

foreach(source IN LISTS AOC_SOURCES)
    file(RELATIVE_PATH target_name "${CMAKE_CURRENT_SOURCE_DIR}" "${source}")
    string(REGEX REPLACE "\\.cpp$" "" target_name "${target_name}")
    string(REPLACE "/" "_" target_name "${target_name}")

    add_executable("${target_name}" "${source}" lib/common.cpp)
    target_include_directories("${target_name}" PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/lib")
    target_compile_features("${target_name}" PRIVATE cxx_std_17)
endforeach()
