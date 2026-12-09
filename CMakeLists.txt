cmake_minimum_required(VERSION 3.16)

# compiler
set(CMAKE_CXX_COMPILER "clang++")
set(CMAKE_C_COMPILER "clang")

# project
set(PROJECT_NAME "app")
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


# ./lib is library directory

set(EXE_NAME "app")

# source path
set(EXE_SOURCE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(IMGUI_SOURCE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include/external/imgui")

# include path
set(EXE_INCLUDE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(IMGUI_INCLUDE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include/external/imgui")

# list up source files

# file(GLOB_RECURSE EXE_SOURCE_LIST
# "${EXE_SOURCE_PATH}/*" IMGUI_SOURCE_LIST
# "${IMGUI_SOURCE_PATH}/*")

# file(GLOB_RECURSE IMGUI_SOURCE_LIST "${IMGUI_SOURCE_PATH}/*")


set(EXE_SOURCE_LIST
    "${EXE_SOURCE_PATH}/0_core/core.cpp"

    "${EXE_SOURCE_PATH}/1_platforms/platform.cpp"

    "${EXE_SOURCE_PATH}/2_resources/resource.cpp"

    "${EXE_SOURCE_PATH}/3_systems/render.cpp"
    "${EXE_SOURCE_PATH}/3_systems/mesh.cpp"
    "${EXE_SOURCE_PATH}/3_systems/physics.cpp"
    "${EXE_SOURCE_PATH}/3_systems/ui.cpp"




    "${EXE_SOURCE_PATH}/editor/main.cpp"

    "${EXE_SOURCE_PATH}/editor/menu_bar.cpp"
    "${EXE_SOURCE_PATH}/editor/hierarchy.cpp"
    # "${EXE_SOURCE_PATH}/editor/inspector.cpp"

    # "${EXE_SOURCE_PATH}/editor/asset.cpp"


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

add_executable(${EXE_NAME} "${EXE_SOURCE_LIST}" "${IMGUI_SOURCE_LIST}")

target_compile_options("${EXE_NAME}" PRIVATE -Wall)
# target_compile_options(my_app PRIVATE -Wall -Wextra)

# include path
target_include_directories(${EXE_NAME} PRIVATE
    "${EXE_INCLUDE_PATH}"
    "${IMGUI_INCLUDE_PATH}")

# precompile headers
target_precompile_headers(${EXE_NAME} PRIVATE
    <glm/glm.hpp>
    <vector>
    <variant>
    <iostream>
    <memory>
)

# shader
target_link_libraries(${EXE_NAME} PRIVATE "SDL3_shadercross")
target_link_libraries(${EXE_NAME} PRIVATE "spirv-cross-cpp")
target_link_libraries(${EXE_NAME} PRIVATE "spirv-cross-core")

# SDL3
target_link_libraries(${EXE_NAME} PRIVATE "SDL3")       # SDL3
target_link_libraries(${EXE_NAME} PRIVATE "SDL3_image") # SDL3 image

# other
target_link_libraries(${EXE_NAME} PRIVATE "assimp")     # bone animation
target_link_libraries(${EXE_NAME} PRIVATE "box3d")      # physics

# required
target_link_libraries(${EXE_NAME} PRIVATE "GL")
target_link_libraries(${EXE_NAME} PRIVATE "m")
target_link_libraries(${EXE_NAME} PRIVATE "pthread")
target_link_libraries(${EXE_NAME} PRIVATE "dl")
target_link_libraries(${EXE_NAME} PRIVATE "rt")

# Display server
target_link_libraries(${EXE_NAME} PRIVATE "X11")
target_link_libraries(${EXE_NAME} PRIVATE "wayland-client")
