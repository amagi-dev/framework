#ifndef ___PHYSICS_HPP___
#define ___PHYSICS_HPP___
#include "0_core/core.hpp"


namespace physics
{
    struct RigidBody
    {
        glm::vec3 position;
        glm::vec3 velocity;
        float mass;
        float restitution; // 反発係数
        bool isStatic; // 静的かどうか
    };

    void Initialize();
    void UpdateRigidBody(RigidBody& body, float deltaTime);


    // core::Handle<core::PhysicsData> Add_Box(const glm::vec3 position,const float size);

    void* RayCast(const glm::vec3 &originPosition,const glm::vec3 &distanceVector);

    void Update();

}

#endif
