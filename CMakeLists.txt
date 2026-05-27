cmake_minimum_required(VERSION 4.2)
project(PBRDeferredRenderer C CXX)

# 保持你选择的 C++20 标准
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -------------------------------------------------------------------------
# 1. 配置 GLAD (4.6 版本)
# -------------------------------------------------------------------------
# 让编译器能找到 GLAD 的头文件 (glad.h)
include_directories(third_party/glad/include)

# 将 glad.c 路径存入变量，后续需要和 main.cpp 一起编译
set(GLAD_SOURCES third_party/glad/src/glad.c)

# -------------------------------------------------------------------------
# 2. 配置 GLFW (通过源码直接构建)
# -------------------------------------------------------------------------
# 关闭 GLFW 自带的文档和测试编译，大幅提升你的首次构建速度
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# 告诉 CMake 深入到 glfw 源码文件夹，执行它自身的编译
add_subdirectory(third_party/glfw)

# -------------------------------------------------------------------------
# 3. 寻找系统自带的 OpenGL 驱动
# -------------------------------------------------------------------------
find_package(OpenGL REQUIRED)

# -------------------------------------------------------------------------
# 4. 生成你的可执行文件
# -------------------------------------------------------------------------
# 自动使用上面定义的项目名 PBRDeferredRenderer，并将 main.cpp 和 glad.c 打包编译
add_executable(${PROJECT_NAME} main.cpp ${GLAD_SOURCES})

# -------------------------------------------------------------------------
# 5. 链接库 (把显卡驱动和编译好的 GLFW 注入到你的 LearnProject 中)
# -------------------------------------------------------------------------
target_link_libraries(${PROJECT_NAME} PRIVATE glfw OpenGL::GL)

# -------------------------------------------------------------------------
# 6. 操作系统兼容性补丁 (针对 Mac 用户的环境预留)
# -------------------------------------------------------------------------
if(APPLE)
    target_link_libraries(${PROJECT_NAME} PRIVATE "-framework Cocoa" "-framework IOKit" "-framework CoreVideo")
endif()