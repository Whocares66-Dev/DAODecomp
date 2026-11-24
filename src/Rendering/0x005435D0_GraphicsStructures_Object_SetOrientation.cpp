#include "GraphicsStructures/Object.h"
#include "Physics/PhysicsObject.h"

// FUNCTION: 0x005435D0
void GraphicsStructures::Object::SetOrientation(const Quaternion* orientation)
{
    float* dst = &this->orientation.x;
    dst[0] = orientation->x;
    dst[1] = orientation->y;
    dst[2] = orientation->z;
    dst[3] = orientation->w;
    placeChanged = true;
    transformsPending = true;
    Physics::PhysicsObject* po = physicsObject;
    if (po != 0) {
        po->SetOrientation((Quaternion*)orientation, (Quaternion*)&lastOrientation);
    }
    lastOrientation.x = this->orientation.x;
    lastOrientation.y = this->orientation.y;
    lastOrientation.z = this->orientation.z;
    lastOrientation.w = this->orientation.w;
}
