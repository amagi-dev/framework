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
set(PROJECT_NAME "share")
project(${PROJECT_NAME} VERSION ${PROJECT_VERSION})

# source path
set(SOURCE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(IMGUI_SOURCE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include/external/imgui")

# include path
set(INCLUDE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(IMGUI_INCLUDE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include/external/imgui")

# list up source files
set(SOURCE_LIST
    "${SOURCE_PATH}/0_core/core.cpp"

    "${SOURCE_PATH}/1_platforms/platform.cpp"

    "${SOURCE_PATH}/2_resources/resource.cpp"

    "${SOURCE_PATH}/3_systems/render.cpp"
    "${SOURCE_PATH}/3_systems/mesh.cpp"
    "${SOURCE_PATH}/3_systems/physics.cpp"
    "${SOURCE_PATH}/3_systems/ui.cpp"

)

# IMGUI source files
set(IMGUI_SOURCE_LIST
    "${IMGUI_SOURCE_PATH}/imgui.cpp"
    "${IMGUI_SOURCE_PATH}/imgui_draw.cpp"
    "${IMGUI_SOURCE_PATH}/imgui_tables.cpp"
    "${IMGUI_SOURCE_PATH}/imgui_widgets.cpp"

    "${IMGUI_SOURCE_PATH}/ImGuizmo.cpp"
    "${IMGUI_SOURCE_PATH}/ImSequencer.cpp"
    "${IMGUI_SOURCE_PATH}/ImVectorEditor.cpp"
    "${IMGUI_SOURCE_PATH}/GraphEditor.cpp"
    "${IMGUI_SOURCE_PATH}/ImCurveEdit.cpp"
    "${IMGUI_SOURCE_PATH}/ImGradient.cpp"

    "${IMGUI_SOURCE_PATH}/backends/imgui_impl_sdl3.cpp"
    "${IMGUI_SOURCE_PATH}/backends/imgui_impl_sdlgpu3.cpp"
)


# IMGUI source files
set(ASSET_BINARY_LIST
    "${CMAKE_CURRENT_SOURCE_DIR}/asset/nerdfont.o"
    "${CMAKE_CURRENT_SOURCE_DIR}/asset/japanese.o"
    "${CMAKE_CURRENT_SOURCE_DIR}/asset/icon.o"
)


add_library(${PROJECT_NAME} STATIC "${SOURCE_LIST}" "${IMGUI_SOURCE_LIST}" "${ASSET_BINARY_LIST}")     # Static library

set_target_properties(${PROJECT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE ON)  # C# options

# compiler options
set_source_files_properties(${SOURCE_LIST} PROPERTIES COMPILE_OPTIONS "-Wall")      # source
set_source_files_properties(${IMGUI_SOURCE_LIST} PROPERTIES COMPILE_OPTIONS "-w")   # IMGUI

# include path
target_include_directories(${PROJECT_NAME} PRIVATE
    "${INCLUDE_PATH}"
    "${IMGUI_INCLUDE_PATH}")

# precompile headers
target_precompile_headers(${PROJECT_NAME} PRIVATE
    <glm/glm.hpp>
    <vector>
    <variant>
    <iostream>
    <memory>
)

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
