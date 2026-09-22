#ifndef ___MATH_HPP___
#define ___MATH_HPP___


#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <filesystem>
#include <vector>
#include <system_error>
#include <assert.h>
#include <strings.h>
#include <string>
#include <vector>

inline glm::mat4 GetViewMatrix(const glm::vec3 &position,const glm::vec3 &targetPosition)
{
    return glm::lookAt(position,targetPosition,glm::vec3(0.0f, 1.0f, 0.0f));
}

inline glm::mat4 GetProjectionMatrix(const float fovAngle,const float aspectRatio)
{
    return glm::perspective(glm::radians(90.0f),16.0f / 9.0f,0.1f,1000.0f);
}

inline glm::mat4 GetShadowMatrix_Directional(const glm::vec3 &centerPosition,const glm::vec3 &direction,const float &areaRadius)
{
    glm::vec3 lightPos = centerPosition - glm::normalize(direction) * (areaRadius * 2.0f);


    // Check if the direction is almost parallel to the up vector
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
    if (glm::abs(glm::dot(glm::normalize(direction),up)) > 0.99f)
    {
        up = glm::vec3(0.0f, 0.0f, 1.0f);
    }

    glm::mat4 lightView = glm::lookAt(lightPos,centerPosition,up);
    glm::mat4 lightProj = glm::ortho(
        -areaRadius, areaRadius,
        -areaRadius, areaRadius,
        0.1f,        areaRadius * 4.0f
    );

    glm::mat4 lightViewProj = lightProj * lightView;
    return lightViewProj;
}


// radian: x is pitch, y is yaw
inline glm::vec3 GetRadianToVector(const glm::vec2 radian)
{
    glm::vec3 vector = glm::vec3(cos(radian.y) * cos(radian.x), sin(radian.x), sin(radian.y) * cos(radian.x));
    vector = glm::normalize(vector);
    return vector;
}


inline glm::mat4 GetModelMatrix_Normal(const glm::vec3 position,const glm::vec3 anglesDegrees,const glm::vec3 scale)
{
    glm::vec3 rad = glm::radians(anglesDegrees);

    // 2. 各軸の個別のクォータニオンを作成
    glm::quat qX = glm::angleAxis(rad.x,glm::vec3(1.0f,0.0f,0.0f));
    glm::quat qY = glm::angleAxis(rad.y,glm::vec3(0.0f,1.0f,0.0f));
    glm::quat qZ = glm::angleAxis(rad.z,glm::vec3(0.0f,0.0f,1.0f));

    glm::quat rotation{1.0f,0.0f,0.0f,0.0f};

    // glmのクォータニオンは左手系で、回転の順序はZ->Y->Xです。UnityのようにY->X->Zの順序で回転させたい場合は、以下のように掛け合わせます。
    rotation = qY * qX * qZ;    // Unity style

    // glm::mat4 positionMatrix = glm::translate(glm::mat4(1.0f),position);
    glm::mat4 rotationMatrix = glm::mat4_cast(rotation);
    glm::mat4 scaleMatrix    = glm::scale(glm::mat4(1.0f),scale);

    glm::mat4 RS = rotationMatrix * scaleMatrix;

    // 逆行列の転置（※スケールに0が含まれないよう注意）
    glm::mat3 normalMatrix3x3 = glm::transpose(glm::inverse(glm::mat3(RS)));

    return glm::mat4(normalMatrix3x3);
}

#endif
