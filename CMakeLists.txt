cmake_minimum_required(VERSION 3.16)

# compiler
set(CMAKE_CXX_COMPILER "g++")
set(CMAKE_C_COMPILER "gcc")


# project
set(PROJECT_NAME "test")
set(PROJECT_VERSION "1.0.0")
project(${PROJECT_NAME} VERSION ${PROJECT_VERSION})
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


# 実行ファイルにインストール先や依存ライブラリの場所を RPATH として埋め込む
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)

# 必要に応じて、ビルドディレクトリ内のパスも実行時に維持する設定
set(CMAKE_BUILD_WITH_INSTALL_RPATH FALSE)
#####################################################################
# project
#####################################################################

set(EXE_NAME "test")

# source path
set(EXE_SOURCE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(IMGUI_SOURCE_PATH "/usr/local/src/imgui")

# include path
set(EXE_INCLUDE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(IMGUI_INCLUDE_PATH "/usr/local/include/imgui")


# list up source files
file(GLOB_RECURSE EXE_SOURCE_LIST "${EXE_SOURCE_PATH}/*")

#file(GLOB_RECURSE IMGUI_SOURCE_LIST "${IMGUI_SOURCE_PATH}/*")

add_executable(${EXE_NAME} "${EXE_SOURCE_LIST}")
target_include_directories(${EXE_NAME} PRIVATE ${EXE_INCLUDE_PATH})



target_link_libraries(${EXE_NAME} PRIVATE "SDL3_shadercross")
target_link_libraries(${EXE_NAME} PRIVATE "SDL3")
target_link_libraries(${EXE_NAME} PRIVATE "box2d")
target_link_libraries(${EXE_NAME} PRIVATE "GL")
target_link_libraries(${EXE_NAME} PRIVATE "m")
target_link_libraries(${EXE_NAME} PRIVATE "pthread")
target_link_libraries(${EXE_NAME} PRIVATE "dl")
target_link_libraries(${EXE_NAME} PRIVATE "rt")
target_link_libraries(${EXE_NAME} PRIVATE "decor-0")
target_link_libraries(${EXE_NAME} PRIVATE "X11")
