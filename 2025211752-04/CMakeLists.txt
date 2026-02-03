cmake_minimum_required(VERSION 3.15)
project(WhightDrawingBoard VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 自动查找工具链
find_program(CMAKE_C_COMPILER gcc)
find_program(CMAKE_CXX_COMPILER g++)
find_program(CMAKE_MAKE_PROGRAM mingw32-make)

if(NOT CMAKE_C_COMPILER OR NOT CMAKE_CXX_COMPILER OR NOT CMAKE_MAKE_PROGRAM)
    message(FATAL_ERROR "无法找到编译器或 make 程序，请确保 MinGW 已安装并添加到 PATH 环境变量中")
endif()

message(STATUS "C 编译器: ${CMAKE_C_COMPILER}")
message(STATUS "C++ 编译器: ${CMAKE_CXX_COMPILER}")
message(STATUS "Make 程序: ${CMAKE_MAKE_PROGRAM}")

# 编译选项
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -static-libgcc -static-libstdc++")

# 包含目录
include_directories(
    ${CMAKE_SOURCE_DIR}
    C:/mingw64/include
)

# 库目录
link_directories(C:/mingw64/lib)

# 源文件
set(SOURCES
    src/lab04.cpp
    src/module1.cpp
    src/module2.cpp
    src/menu.cpp
    src/draw.cpp
    src/globals.cpp
    src/EgeInput.cpp
    src/file.cpp
)

# 创建可执行文件
add_executable(lab04 ${SOURCES})

# 直接链接库（不进行find_library检查）
target_link_libraries(lab04 
    -LC:/mingw64/lib
    -lgraphics
    -lgdi32
    -lgdiplus
    -luuid
    -lmsimg32
    -limm32
    -lole32
    -loleaut32
    -lwinmm
)

# 输出目录
set_target_properties(lab04 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

message(STATUS "项目配置完成!")
message(STATUS "源文件数量: ${SOURCES}")