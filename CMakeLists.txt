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

target_link_libraries(main
    PRIVATE
        tensor
)

foreach(target tensor main)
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