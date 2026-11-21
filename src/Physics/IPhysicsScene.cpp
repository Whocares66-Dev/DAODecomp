#include "../../include/Physics/IPhysicsScene.h"

void __cdecl operator delete(void*);

// From src/Physics/0x00821410_Physics_IPhysicsScene_IPhysicsScene.cpp
// FUNCTION: 0x00821410
Physics::IPhysicsScene::~IPhysicsScene() {}

// From src/Physics/0x00821420_Physics_IPhysicsScene_scalardeletingdestructor.cpp
// FUNCTION: 0x00821420
Physics::IPhysicsScene* Physics::IPhysicsScene::DeletingDestructor(unsigned char flags) {
    this->IPhysicsScene::~IPhysicsScene();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
