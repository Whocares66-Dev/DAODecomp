#include "CWalkHitInfo.h"
#include "CCArea.h"
#include "CCCreature.h"
#include <math.h>

// inline here, as in the exe (out of line copy 0x0069F740 for the callers that call it)
inline Math::CollisionOutputParameter::~CollisionOutputParameter() {}

// FUNCTION: 0x006A5DE0
void CCCreature::SnapToGround(float* position)
{
    if (GetArea() != 0)
    {
        RefreshGroundCache();
        float fVar1 = groundHeight;
        volatile float z = this->position.z;
        position[2] = z;
        position[2] = GetArea()->GroundHeight(position, 0, 0);
        float h = GetHeight(0);
        float diff = position[2] - fVar1;
        if (fabs(diff) > h)
        {
            CWalkHitInfo hit;
            Math::Vector4f a0;
            Math::Vector4f start;
            start.x = position[0];
            start.y = position[1];
            Math::Vector4f a80;
            a80.x = 0; a80.y = 0; a80.z = 0;
            a0.x = 0; a0.y = 0; a0.z = 0;
            start.z = h + fVar1;
            // CCArea.h declares the hit record as HitInfo; the caller's is a CWalkHitInfo
            unsigned char r = GetArea()->RaycastAllSegmentWalk(&this->position.v, &start.v, &a80.v, &a0.v, (HitInfo*)&hit);
            if (r == 0)
            {
                position[2] = fVar1;
            }
        }
    }
}