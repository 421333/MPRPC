cmake_minimum_required(VERSION 3.10)
project(mprpc)

# 生成debug版本，可以进行debug调试
set(CMAKE_BUILD_TYPE "Debug")

# 可执行程序的输出路径
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)
# 项目库文件的输出路径
set(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/lib)


# 头文件搜索路径
include_directories(${PROJECT_SOURCE_DIR}/src/include)
include_directories(${PROJECT_SOURCE_DIR}/example)
# 库文件的搜索路径
link_directories(${PROJECT_SOURCE_DIR}/lib)

# 子目录
# src包含了mprpc框架所有的相关代码
add_subdirectory(src)
# example包含了mprpc框架使用的示例代码
add_subdirectory(example)
