cmake_minimum_required(VERSION 3.20)
project(CMake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ==========================================
# 1. 可执行目标
# ==========================================
add_executable(CMake
    src/main.cpp
    src/Config.cpp
)

# ==========================================
# 2. 头文件
# ==========================================
target_include_directories(CMake PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/raylib/include
)

# ==========================================
# 3. 链接 raylib
#    raudio（音频模块）已经编进 raylib.lib，
#    不需要额外链接任何音频库
# ==========================================
target_link_directories(CMake PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/raylib/lib
)

target_link_libraries(CMake PRIVATE
    raylib
    winmm       # raudio 在 Windows 上的 WASAPI 后端要用
    ole32       # COM 初始化，WASAPI 依赖
    shell32
    opengl32
    gdi32
)

# ==========================================
# 4. 目标属性
# ==========================================
set_target_properties(CMake PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:CMake>"
)

# ==========================================
# 5. 编译后把 res 目录整体拷到 exe 旁边
#    这样代码里用 GetApplicationDirectory() + "res/..." 就能找到
# ==========================================
add_custom_command(TARGET CMake POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/res"
        "$<TARGET_FILE_DIR:CMake>/res"
    COMMENT "搬运 res 资源目录"
)