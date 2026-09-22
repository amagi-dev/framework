#ifndef ___SHARE_HPP___
#define ___SHARE_HPP___


/*
 * NOTE: share to internal and user
 *
 * */


enum class ShaderStage
{
    Vertex,
    Fragment

};

enum class RenderType
{
    Shadow,
    Color,
    Depth,
    AlphaBlend,
    None
};


enum class Culling
{
    Front,
    Back,
    None,
};

struct UniformBuffer
{
    void* data = NULL;
    size_t size = 0;
};

struct PipelineInfo
{
    bool canWriteDepth = true;
    bool canWriteColor = true;
    Culling cull = Culling::Back;
};

struct RenderPassInfo
{
    glm::vec3 clearColor = glm::vec3(0.0f, 0.0f, 0.0f);
    float clearDepth = 1.0f;
};


namespace resource_tag
{
    struct Shader{};
    struct Model{};
    struct Texture{};

    struct RenderPass{};
    struct Pipeline{};
    struct RenderTexture{};
}

enum class Cull
{
    Front,
    Back,
    None,
};


template <typename type>
struct Handle
{
private:
    uint32_t id;
public:
    bool getValid() const
    {
        if(id == 0)
        {
            return false;
        }
        else
        {
            return true;
        }
    }

    uint32_t getId() const
    {
        return id;
    }

    explicit Handle(const int32_t &handle)
    {
        id = handle;
    };

    Handle()
    {
        id = 0;
    };

    bool operator == (const Handle<type> &handle)const
    {
        if(getValid() && handle.getValid())
        {
            if(id == handle.id)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            assert(false && "Handle is not valid");
        }
    }

    //
    // bool operator && (const bool &flag)const
    // {
    //     if(isValid() && flag)
    //     {
    //
    //     }
    //     else
    //     {
    //         return false;
    //     }
    // }
    //
    //

};



#endif
