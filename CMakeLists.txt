cmake_minimum_required(VERSION 3.10)
project(MusicPlayer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含头文件目录
include_directories(${CMAKE_SOURCE_DIR}/include)

# 添加源文件
set(SOURCES
    src/main.cpp
    src/AudioPlayer.cpp
    src/Playlist.cpp
)

# 创建可执行文件
add_executable(MusicPlayer ${SOURCES})

# Windows平台链接winmm库
if(WIN32)
    target_link_libraries(MusicPlayer winmm)
endif()

# Linux平台链接相关库
if(UNIX AND NOT APPLE)
    target_link_libraries(MusicPlayer pthread m dl)
endif()

# macOS平台链接相关框架
if(APPLE)
    target_link_libraries(MusicPlayer "-framework CoreAudio" "-framework AudioToolbox" "-framework CoreFoundation")
endif()
