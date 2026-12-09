#ifndef ___CORE_HPP___
#define ___CORE_HPP___


#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_timer.h>
// #include <SDL3_image/SDL_image.h>

#include <SDL3_shadercross/SDL_shadercross.h>

#include "box3d/box3d.h"

#include "imgui.h"
#include "ImGuizmo.h"
#include "imconfig.h"
#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_sdlgpu3.h>

#include <spirv_cross/spirv.hpp>
#include <spirv_cross/spirv_hlsl.hpp>

#include <assimp/Importer.hpp>
#include <assimp/light.h>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <memory.h>
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <strings.h>

#include <iostream>
#include <filesystem>
#include <vector>
#include <system_error>
#include <string>
#include <vector>


/*NOTE: Math,Error,Log,Memory
 *
 * */

using handle = unsigned long;
namespace core
{

   // window size
    const int windowWidth =  2560; // width
    const int windowHeight =  1440; // height



    template<typename T>
    struct Handle
    {
        unsigned int index;         // index number
        unsigned int generation;    // generation level
    };

    void PrintLog(void* data);

    // struct Ray
    // {
    //     glm::vec3 origin = glm::vec3(0.0f, 0.0f, 0.0f);
    //     glm::vec3 direction = glm::vec3(0.0f, 0.0f, 0.0f);  // distance vector
    // };
    //
    // Box3D
    // struct PhysicsData
    // {
    //     b3BodyId bodyId = { };
    //     b3BodyDef bodyDef = { };
    //     b3ShapeId shapeId = { };
    // };
    //
}



#endif
