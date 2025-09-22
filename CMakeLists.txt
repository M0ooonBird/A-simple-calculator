cmake_minimum_required(VERSION 3.18) 
project(Calculator LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


file(GLOB_RECURSE SOURCE_FILES 
    "src/*.cpp"    # C++ 源文件
)
# 自动扫描头文件目录
file(GLOB_RECURSE HEADER_FILES "include/*.h" "include/*.hpp")


# 创建可执行文件/库
add_executable(Calculator ${SOURCE_FILES})

# 包含头文件目录
target_include_directories(Calculator PRIVATE include)

# IDE中显示头文件
target_sources(Calculator PRIVATE
    ${HEADER_FILES}
)