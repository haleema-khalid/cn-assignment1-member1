cmake_minimum_required(VERSION 3.16)
project(netlab_daytime CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

foreach(target_name hello daytime_server daytime_client daytime_server2 daytime_client2)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${target_name}.cpp")
        add_executable(${target_name} ${target_name}.cpp)
    endif()
endforeach()
