cmake_minimum_required(VERSION 3.14)
project(mialib LANGUAGES C)

add_library(mialib INTERFACE)
target_include_directories(mialib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(mialib INTERFACE c_std_11)

if(UNIX)
    target_link_libraries(mialib INTERFACE m)
endif()
