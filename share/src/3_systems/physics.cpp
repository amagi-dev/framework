#include "3_systems/physics.hpp"
#include "box3d/box3d.h"

namespace physics
{
    //
    // static b3WorldDef worldDef = b3DefaultWorldDef();
    // static b3WorldId worldId = { };
    // static std::vector<core::PhysicsData> physicsDataList;
    //
    // void Initialize()
    // {
    //     worldDef.gravity = (b3Vec3){0.0f,0.0f,0.0f};
    //     worldId = b3CreateWorld(&worldDef);
    // }
    //
    // core::Handle<core::PhysicsData> Add_Box(const glm::vec3 position,const float size)
    // {
    //     b3BodyDef bodyDef = b3DefaultBodyDef();
    //     bodyDef.type = b3_dynamicBody;
    //     bodyDef.position = (b3Vec3){position.x,position.y,position.z};
    //
    //     b3BodyId bodyId = b3CreateBody(worldId,&bodyDef);
    //
    //     b3BoxHull dynamicBox = b3MakeCubeHull(size);
    //
    //     b3ShapeDef shapeDef = b3DefaultShapeDef();
    //     shapeDef.density = 1.0f;
    //     shapeDef.baseMaterial.friction = 0.0f;
    //     shapeDef.isSensor = true;
    //     shapeDef.enableSensorEvents = true;
    //
    //     b3ShapeId shapeId = b3CreateHullShape(bodyId,&shapeDef,&dynamicBox.base);
    //
    //     physicsDataList.push_back({bodyId,bodyDef,shapeId});
    //
    //     return core::Handle<core::PhysicsData>(physicsDataList.size() - 1);
    // }
    //
    //
    //
    // void* RayCast(const glm::vec3 &originPosition,const glm::vec3 &distanceVector)
    // {
    //     b3Pos rayFrom = (b3Pos){ originPosition.x,originPosition.y,originPosition.z };
    //     b3Vec3 rayTo = (b3Vec3){ originPosition.x + distanceVector.x,originPosition.y + distanceVector.y,originPosition.z + distanceVector.z };
    //
    //     b3QueryFilter filter = b3DefaultQueryFilter();
    //     b3RayResult r = b3World_CastRayClosest(worldId,rayFrom,rayTo,filter);
    //
    //     if(r.hit)
    //     {
    //         // std::cout<<"Hit"<<std::endl;
    //         return b3Shape_GetUserData(r.shapeId);
    //     }
    //
    //     return NULL;
    // }
    //
    //
    //
    // void Update()
    // {
    //     b3World_Step(worldId,1.0f / 60.0f,4);
    //
    //     b3SensorEvents sensorEvents = b3World_GetSensorEvents(worldId);
    //
    //     for (int i = 0; i < sensorEvents.beginCount; ++i)
    //     {
    //         b3SensorBeginTouchEvent* beginTouch = sensorEvents.beginEvents + i;
    //
    //         void* data = b3Shape_GetUserData(beginTouch->visitorShapeId);
    //         if(data != NULL)
    //         {
    //             // std::cout<<"Begin"<<std::endl;
    //         }
    //     }
    //
    //     for (int i = 0; i < sensorEvents.endCount; ++i)
    //     {
    //         b3SensorEndTouchEvent* endTouch = sensorEvents.endEvents + i;
    //
    //         if (b3Shape_IsValid(endTouch->visitorShapeId))
    //         {
    //             void* data = b3Shape_GetUserData(endTouch->visitorShapeId);
    //
    //             if(data != NULL)
    //             {
    //                 // std::cout<<"End"<<std::endl;
    //             }
    //         }
    //     }
    //
    //
    // }
    //
}

