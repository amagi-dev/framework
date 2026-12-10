cmake_minimum_required(VERSION 3.16)

# compiler
set(CMAKE_CXX_COMPILER "clang++")
set(CMAKE_C_COMPILER "clang")

# project
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_SKIP_BUILD_RPATH FALSEsudo ldconfig)
set(CMAKE_INSTALL_RPATH "/usr/local/lib" "/usr/local/lib64")
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)

set(PROJECT_VERSION "0.0.0")
set(PROJECT_NAME "editor")
project(${PROJECT_NAME} VERSION ${PROJECT_VERSION})

# source path
set(SOURCE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/src")

set(IMGUI_INCLUDE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../share/include/external/imgui")
set(SHARE_INCLUDE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../share/include")

# list up source files
set(SOURCE_LIST
    "${SOURCE_PATH}/menu_bar.cpp"
    "${SOURCE_PATH}/hierarchy.cpp"
    "${SOURCE_PATH}/inspector.cpp"
    "${SOURCE_PATH}/asset.cpp"
    # "${SOURCE_PATH}/scene.cpp"

    "${SOURCE_PATH}/main.cpp"
)

# exeute build
add_executable(${PROJECT_NAME} "${SOURCE_LIST}")

# compiler options
set_source_files_properties(${SOURCE_LIST} PROPERTIES COMPILE_OPTIONS "-Wall")

# include path
target_include_directories(${PROJECT_NAME} PRIVATE "${SHARE_INCLUDE_PATH}" "${IMGUI_INCLUDE_PATH}")

# precompile headers
target_precompile_headers(${PROJECT_NAME} PRIVATE
    <glm/glm.hpp>
    <vector>
    <variant>
    <iostream>
    <memory>
)


# share
target_link_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../share/build/linux")
target_link_libraries(${PROJECT_NAME} PRIVATE "share")


# shader
target_link_libraries(${PROJECT_NAME} PRIVATE "SDL3_shadercross")
target_link_libraries(${PROJECT_NAME} PRIVATE "spirv-cross-cpp")
target_link_libraries(${PROJECT_NAME} PRIVATE "spirv-cross-core")

# SDL3
target_link_libraries(${PROJECT_NAME} PRIVATE "SDL3")       # SDL3
target_link_libraries(${PROJECT_NAME} PRIVATE "SDL3_image") # SDL3 image

# other
target_link_libraries(${PROJECT_NAME} PRIVATE "assimp")     # bone animation
target_link_libraries(${PROJECT_NAME} PRIVATE "box3d")      # physics

# required
target_link_libraries(${PROJECT_NAME} PRIVATE "GL")
target_link_libraries(${PROJECT_NAME} PRIVATE "m")
target_link_libraries(${PROJECT_NAME} PRIVATE "pthread")
target_link_libraries(${PROJECT_NAME} PRIVATE "dl")
target_link_libraries(${PROJECT_NAME} PRIVATE "rt")

# display server
target_link_libraries(${PROJECT_NAME} PRIVATE "X11")
target_link_libraries(${PROJECT_NAME} PRIVATE "wayland-client")
