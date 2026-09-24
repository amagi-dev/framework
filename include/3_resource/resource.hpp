#ifndef ___RESOURCE_HPP___
#define ___RESOURCE_HPP___

#include "2_render/render.hpp"

#include <vector>
#include <string>

/* NOTE:
 * CPU resource only
 * */
namespace resource
{

    struct Model_Handle
    {
        const std::string path = NULL;
        const unsigned long id = 0;
    };

    struct Shader_Handle
    {
        const std::string path = NULL;
        const unsigned long id = 0;
    };

    struct Pipeline_Handle
    {
        const unsigned long id = 0;
    };

    struct RenderPass_Handle
    {
        const unsigned long id = 0;
    };





    Model_Handle LoadModel(const char* path);
    Shader_Handle LoadShader(const char* path);
}

#endif


