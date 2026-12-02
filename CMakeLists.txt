cmake_minimum_required(VERSION 3.25)

project(AlgorithmsXX VERSION 0.1.0 LANGUAGES CXX)

add_library(AlgorithmsXX INTERFACE)
add_library(AlgorithmsXX::AlgorithmsXX ALIAS AlgorithmsXX)

target_compile_features(AlgorithmsXX INTERFACE cxx_std_23)

target_include_directories(AlgorithmsXX INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

option(ALGORITHMSXX_BUILD_TESTS "Build AlgorithmsXX tests" ${PROJECT_IS_TOP_LEVEL})

if(ALGORITHMSXX_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()