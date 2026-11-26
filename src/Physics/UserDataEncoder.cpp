#include "Physics/UserDataEncoder.h"
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"
#include <string.h>
#include <stdlib.h>

template<> void std::vector<Physics::ActorUserRecord>::resize(size_type);

template<> void std::vector<Physics::ShapeUserRecord>::resize(size_type);


// From src/Physics/0x0082A2B0_Physics_UserDataEncoder_UserDataEncoder.cpp
// FUNCTION: 0x0082A2B0
Physics::UserDataEncoder::UserDataEncoder(int count, PhysicsScene* scene)
    : actorRecords(0), shapeRecords(0), unk2C(0)
{
    actorRecordCount = 0;
    shapeRecordCount = 0;
    properties = 0;
    propertiesCapacity = 0;
    this->scene = scene;
    actorRecords.resize(count);
    shapeRecords.resize(count * 2);
    unk2C.ReserveIfAboveSize(count * 2);
}

// From src/Physics/0x0082A6F0_Physics_UserDataEncoder_NXU_notifyActor.cpp
// FUNCTION: 0x0082A6F0
void Physics::UserDataEncoder::NXU_notifyActor(NxActor* actor, const char* userProperties)
{
    if (scene != 0) {
        int len = strlen(userProperties);
        if (propertiesCapacity < len) {
            ::operator delete(properties);
            properties = (char*)::operator new(len + 1);
            propertiesCapacity = len;
        }
        char* dst = properties;
        const char* src = userProperties;
        char c;
        do {
            c = *src;
            *dst = c;
            src++;
            dst++;
        } while (c != 0);
        scene->RecordLoadedActor(actor);
        char* context = 0;
        char* token = strtok_s(properties, ",", &context);
        int id = atoi(token);
        ShapeUserRecord* shapeRecords = scene->shapeUserRecords;
        if (id != -1) {
            actor->userData = &scene->actorUserRecords[actorRecordCount];
            actorRecordCount++;
        }
        unsigned int count = actor->getNbShapes();
        NxShape* const* shapes = actor->getShapes();
        unsigned int i = 0;
        if (count > 0) {
            do {
                char* shapeToken = strtok_s(0, ",", &context);
                int shapeId = atoi(shapeToken);
                if (shapeId != -1) {
                    shapes[i]->userData = &shapeRecords[shapeRecordCount];
                    shapeRecordCount++;
                    shapes[i]->setGroup(5);
                }
                i++;
            } while (i < count);
        }
    }
}
