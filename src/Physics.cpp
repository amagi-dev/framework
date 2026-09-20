#include "Physics.hpp"

#include <box3d/id.h>
#include <box3d/math_functions.h>
#include <glm/gtc/type_ptr.hpp>

static b3WorldDef worldDef = { };
static b3WorldId worldId = { };

struct ID
{
    b3BodyId bodyId = { };
    b3BodyDef bodyDef = { };
    b3ShapeId shapeId = { };

};

static std::vector<ID> list;



void Physics::Init(const glm::vec3 &gravity)
{
    worldDef = b3DefaultWorldDef();

    b3Vec3 g;
    g.x = gravity.x;
    g.y = gravity.y;
    g.z = gravity.z;

    worldDef.gravity = g;

    worldId = b3CreateWorld(&worldDef);
}

void Physics::Add(const glm::vec3 &position)
{
    b3BodyDef bodyDef = b3DefaultBodyDef();
    bodyDef.type = b3_dynamicBody;
    bodyDef.position = (b3Vec3){ position.x, position.y, position.z };

    b3BodyId bodyId = b3CreateBody(worldId, &bodyDef);

    b3BoxHull dynamicBox = b3MakeCubeHull(1.0f);

    b3ShapeDef shapeDef = b3DefaultShapeDef();
    shapeDef.density = 1.0f;
    shapeDef.baseMaterial.friction = 0.0f;
    shapeDef.isSensor = true;
    shapeDef.enableSensorEvents = true;

    b3ShapeId shapeId = b3CreateHullShape(bodyId, &shapeDef, &dynamicBox.base);


    list.emplace_back(ID{ bodyId,bodyDef,shapeId });
}

void* Physics::RayCast(const glm::vec3 &originPosition,const glm::vec3 &distanceVector)
{
    b3Pos rayFrom = (b3Pos){ originPosition.x,originPosition.y,originPosition.z };
    b3Vec3 rayTo = (b3Vec3){ originPosition.x + distanceVector.x, originPosition.y + distanceVector.y, originPosition.z + distanceVector.z };

    b3QueryFilter filter = b3DefaultQueryFilter();

    b3RayResult r = b3World_CastRayClosest(worldId,rayFrom,rayTo,filter);
    if(r.hit)
    {
        std::cout<<"Hit"<<std::endl;
        return b3Shape_GetUserData(r.shapeId);
    }

    return NULL;
}
void Physics::Update()
{
    b3World_Step(worldId,1.0f / 60.0f,4);

    b3SensorEvents sensorEvents = b3World_GetSensorEvents(worldId);

    for (int i = 0; i < sensorEvents.beginCount; ++i)
    {
        b3SensorBeginTouchEvent* beginTouch = sensorEvents.beginEvents + i;

        void* data = b3Shape_GetUserData(beginTouch->visitorShapeId);
        if(data != NULL)
        {
            std::cout<<"Begin"<<std::endl;
        }
    }

    for (int i = 0; i < sensorEvents.endCount; ++i)
    {
        b3SensorEndTouchEvent* endTouch = sensorEvents.endEvents + i;

        if (b3Shape_IsValid(endTouch->visitorShapeId))
        {
            void* data = b3Shape_GetUserData(endTouch->visitorShapeId);

            if(data != NULL)
            {
                std::cout<<"End"<<std::endl;
            }
        }
    }


}


