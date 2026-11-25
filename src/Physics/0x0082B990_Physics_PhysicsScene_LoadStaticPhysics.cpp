#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"
#include "Physics/UserDataEncoder.h"
#include <string.h>

// FUNCTION: 0x0082B990
bool Physics::PhysicsScene::LoadStaticPhysics(void* data, bool flag)
{
    char* cur = (char*)data;
    bool result = false;
    if (cur != 0) {
        cur += 4;
        int size = *(int*)cur;
        cur += 4;
        NxPhysicsSDK& sdk = nxScene->getPhysicsSDK();
        NXU::NxuPhysicsCollection* collection = NXU::loadCollection("Static Physics", flag ? NXU::FT_XML : NXU::FT_BINARY, cur, size);
        cur += size;
        unsigned int actorCount = *(unsigned int*)cur;
        cur += 4;
        if (actorCount != 0) {
            ActorUserRecord* records = new ActorUserRecord[actorCount];
            actorUserRecords = records;
            if (records) memcpy(records, cur, actorCount * sizeof(ActorUserRecord));
        }
        cur += actorCount * sizeof(ActorUserRecord);
        unsigned int shapeCount = *(unsigned int*)cur;
        cur += 4;
        if (shapeCount != 0) {
            ShapeUserRecord* records = new ShapeUserRecord[shapeCount];
            shapeUserRecords = records;
            if (records) memcpy(records, cur, shapeCount * sizeof(ShapeUserRecord));
        }
        ReleaseStaticSecondaryObjects();
        ReleaseStaticActors();
        if (collection != 0) {
            UserDataEncoder encoder(6000, this);
            if (NXU::instantiateCollection(collection, sdk, nxScene, 0, &encoder)) {
                NXU::releaseCollection(collection);
                NXU::releasePersistentMemory();
                staticPhysicsLoaded = true;
                result = true;
            }
        }
        if (!result) {
            ReleaseStaticActors();
            ReleaseStaticSecondaryObjects();
            if (actorUserRecords != 0) {
                delete[] actorUserRecords;
                actorUserRecords = 0;
            }
            if (shapeUserRecords != 0) {
                delete[] shapeUserRecords;
                shapeUserRecords = 0;
            }
        }
    }
    return result;
}