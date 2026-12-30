cmake_minimum_required(VERSION 3.20)
project(CMake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ==========================================
# 1. 创建可执行目标 (必须先创建)
# ==========================================
add_executable(CMake
    src/main.cpp
    src/Config.cpp
)

# ==========================================
# 2. 配置头文件目录
# ==========================================
set(FMOD_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/vendor/FMOD")

target_include_directories(CMake PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/raylib/include
    "${FMOD_ROOT}/core/inc"
    "${FMOD_ROOT}/studio/inc"
)

# ==========================================
# 3. 链接库
# ==========================================
target_link_directories(CMake PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/raylib/lib
)

target_link_libraries(CMake PRIVATE
    raylib
    "${FMOD_ROOT}/core/lib/x64/fmod_vc.lib"
    "${FMOD_ROOT}/studio/lib/x64/fmodstudio_vc.lib"
    winmm
    opengl32
    gdi32
)

# ==========================================
# 4. 设置目标属性 (合并在一起写，注意直接写 CMake，不加 ${})
# ==========================================
set_target_properties(CMake PROPERTIES
    # 设置 MSVC 运行时库
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    # 让程序在调试时，自动把 exe 所在的目录作为当前工作目录 (让它变机灵的关键！)
    DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:CMake>"
)

# ==========================================
# 5. 编译后自动拷贝资源 (DLL + Bank 文件)
# ==========================================

# 【关键修改】把变量定义提前！
set(FMOD_BANKS_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/res/Audio/Desktop")

# 5.0 拷贝 FMOD DLL  ← 新加的，放前面
add_custom_command(TARGET CMake POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${FMOD_ROOT}/core/lib/x64/fmod.dll"
        "${FMOD_ROOT}/studio/lib/x64/fmodstudio.dll"
        "$<TARGET_FILE_DIR:CMake>"
    COMMENT "搬运 FMOD DLL"
)

# 5.1 拷贝 Bank  ← 你原来那段，原封不动留着
add_custom_command(TARGET CMake POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${FMOD_BANKS_SRC_DIR}/Master.bank"
        "${FMOD_BANKS_SRC_DIR}/Master.strings.bank"
        "${FMOD_BANKS_SRC_DIR}/SFX.bank"
        "${FMOD_BANKS_SRC_DIR}/SFX.assets.bank"
        "$<TARGET_FILE_DIR:CMake>"
    COMMENT "搬运 FMOD Bank 文件"
)

