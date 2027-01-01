cmake_minimum_required(VERSION 3.20)

project(mnist-in-c
    VERSION 1.0.0
    LANGUAGES C
)

add_executable(main
    src/main.c
)

target_compile_features(main PRIVATE c_std_99)

add_library(tensor
    src/tensor.c
)

target_compile_features(tensor PUBLIC c_std_99)

target_include_directories(tensor
    PUBLIC
        include
)

add_library(print_dtypes
    src/print_dtypes.c
)

target_compile_features(print_dtypes PUBLIC c_std_99)

target_include_directories(print_dtypes
    PUBLIC
        include
)

add_library(mnist
    src/mnist.c
)

target_compile_features(mnist PUBLIC c_std_99)

target_include_directories(mnist
    PUBLIC
        include
)

add_library(activations
    src/activations.c
)

target_compile_features(activations PUBLIC c_std_99)

target_include_directories(activations
    PUBLIC
        include
)

target_link_libraries(main
    PRIVATE
        tensor
        mnist
        activations
)

target_link_libraries(tensor
    PRIVATE
        print_dtypes
)

target_link_libraries(mnist
    PRIVATE
        tensor
)

target_link_libraries(activations
    PRIVATE
        tensor
)

foreach(target activations mnist tensor print_dtypes main)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /WX)
    else()
        target_compile_options(${target} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Werror
        )
    endif()
endforeach()