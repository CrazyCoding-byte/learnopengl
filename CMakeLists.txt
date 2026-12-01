cmake_minimum_required(VERSION 3.15)

project(DEMO1)
# 有makefile的需要自己编译 有cmakelist 要用add_subdirectory 然后再链接
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# ===== 添加GLAD ===== 制作的静态库默认会在build目录下
include_directories(lib/glad/include)
add_library(glad STATIC lib/glad/src/glad.c)
# ===== 添加GLFW =====
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
# add_subdirectory 的作用就是让主项目的 CMake 去 
# “调用” GLFW 自己的编译配置，自动完成 GLFW 的编译，而不用你手动在主项目里写 GLFW 的编译逻辑（比如收集 GLFW 的源文件、设置编译宏等）
add_subdirectory(lib/glfw)

# ===== 添加GLEW =====
file(GLOB GLEW_SOURCES "lib/glew/src/*.c")
add_library(glew STATIC ${GLEW_SOURCES})
target_include_directories(glew PUBLIC lib/glew/include)
target_compile_definitions(glew PUBLIC GLEW_STATIC)  # 静态编译宏（Windows可选）

# ===== 定义可执行文件 =====
add_executable(${PROJECT_NAME} src/1/1.1buildTrangle.cpp)

# ===== 头文件目录 =====
target_include_directories(${PROJECT_NAME} PUBLIC
    lib/glad/include
    lib/glm
    lib/glew/include
)

# ===== 链接库 =====
target_link_libraries(${PROJECT_NAME} PUBLIC
    glad
    glfw
    glew
)

# Windows额外链接OpenGL库
if(WIN32)
    target_link_libraries(${PROJECT_NAME} PUBLIC opengl32.lib)
endif()