cmake_minimum_required(VERSION 3.16)

# compiler
set(CMAKE_CXX_COMPILER "g++")
set(CMAKE_C_COMPILER "gcc")


# project
set(PROJECT_NAME "test")
set(PROJECT_VERSION "1.0.0")

project(${PROJECT_NAME} VERSION ${PROJECT_VERSION})
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_SKIP_BUILD_RPATH FALSEsudo ldconfig)
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)
set(CMAKE_INSTALL_RPATH "/usr/local/lib" "/usr/local/lib64")
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)


#####################################################################
# project
#####################################################################

set(EXE_NAME "test")

# source path
set(EXE_SOURCE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(IMGUI_SOURCE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lib/imgui/src")

# include path
set(EXE_INCLUDE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(IMGUI_INCLUDE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lib/imgui/include")

# list up source files
file(GLOB_RECURSE EXE_SOURCE_LIST "${EXE_SOURCE_PATH}/*" IMGUI_SOURCE_LIST "${IMGUI_SOURCE_PATH}/*")


add_executable(${EXE_NAME} "${EXE_SOURCE_LIST}" "${IMGUI_SOURCE_LIST}")

target_include_directories(${EXE_NAME} PRIVATE "${EXE_INCLUDE_PATH}" "${IMGUI_INCLUDE_PATH}")


target_link_libraries(${EXE_NAME} PRIVATE "SDL3_shadercross")
target_link_libraries(${EXE_NAME} PRIVATE "SDL3")
target_link_libraries(${EXE_NAME} PRIVATE "SDL3_image")
target_link_libraries(${EXE_NAME} PRIVATE "assimp")
#target_link_libraries(${EXE_NAME} PRIVATE "box2d")
target_link_libraries(${EXE_NAME} PRIVATE "GL")
target_link_libraries(${EXE_NAME} PRIVATE "m")
target_link_libraries(${EXE_NAME} PRIVATE "pthread")
target_link_libraries(${EXE_NAME} PRIVATE "dl")
target_link_libraries(${EXE_NAME} PRIVATE "rt")
#target_link_libraries(${EXE_NAME} PRIVATE "decor-0")
target_link_libraries(${EXE_NAME} PRIVATE "X11")
