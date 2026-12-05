#include "0_core/core.hpp"


namespace core
{

    inline void Error_Assert(const char* message)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"%s",message);
    }

    // view matrix
    inline glm::mat4 GetViewMatrix(const glm::vec3 &position,const glm::vec3 &targetPosition)
    {
        return glm::lookAt(position,targetPosition,glm::vec3(0.0f, 1.0f, 0.0f));
    }

    // projection matrix
    inline glm::mat4 GetProjectionMatrix(const float fovAngle,const float aspectRatio)
    {
        return glm::perspective(glm::radians(190.0f),aspectRatio,0.1f,1000.0f);
    }

    // modle matrix
    inline glm::mat4 GetModelMatrix(const glm::vec3 position,const glm::vec3 anglesDegrees,const glm::vec3 scale)
    {
        glm::vec3 rad = glm::radians(anglesDegrees);    // convert to radion

        glm::quat qX = glm::angleAxis(rad.x,glm::vec3(1.0f,0.0f,0.0f));
        glm::quat qY = glm::angleAxis(rad.y,glm::vec3(0.0f,1.0f,0.0f));
        glm::quat qZ = glm::angleAxis(rad.z,glm::vec3(0.0f,0.0f,1.0f));

        glm::quat rotation{1.0f,0.0f,0.0f,0.0f};

        rotation = qY * qX * qZ;    // unity style

        glm::mat4 positionMatrix = glm::translate(glm::mat4(1.0f),position);
        glm::mat4 rotationMatrix = glm::mat4_cast(rotation);
        glm::mat4 scaleMatrix    = glm::scale(glm::mat4(1.0f),scale);

        glm::mat4 modelMatrix = positionMatrix * rotationMatrix * scaleMatrix;

        return modelMatrix;
    }

    // view projection matrix
    inline glm::mat4 GetViewProjectionMatrix(const glm::mat4 &projection,const glm::mat4 &view)
    {
        return projection * view;
    }


};
