
cmake_minimum_required(VERSION 3.16)

project(modern_cpp_learning
    VERSION 1.0
    LANGUAGES CXX
)

# 使用 C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 默认使用 Debug 构建
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# 编译警告
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# 第一阶段：C++ 核心进阶
add_subdirectory(stage1_core)

# 第二阶段：C++11 / 14 / 17 特性
add_subdirectory(stage2_cpp17)

# 学习linux下select、epoll特性
add_subdirectory(linux-network-learning)