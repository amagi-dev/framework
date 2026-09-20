#ifndef ___PHYSICS_HPP___
#define ___PHYSICS_HPP___

#include <box3d/box3d.h>
#include <glm/glm.hpp>

namespace Physics
{
    void Init(const glm::vec3 &gravity);
    void Add(const glm::vec3 &position);
    void Update();



    void* RayCast(const glm::vec3 &originPosition,const glm::vec3 &distanceVector);

}


#endif
