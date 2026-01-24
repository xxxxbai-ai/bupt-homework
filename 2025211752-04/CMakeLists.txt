cmake_minimum_required(VERSION 3.15)
project(WhightDrawingBoard VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 手动设置工具链
set(CMAKE_C_COMPILER "C:/mingw64/bin/gcc.exe")
set(CMAKE_CXX_COMPILER "C:/mingw64/bin/g++.exe")
set(CMAKE_MAKE_PROGRAM "C:/mingw64/bin/mingw32-make.exe")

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