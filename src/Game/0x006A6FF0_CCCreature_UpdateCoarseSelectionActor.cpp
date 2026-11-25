// Candidate for 0x006A6FF0 CCCreature::UpdateCoarseSelectionActor. Check: python tools/daocheck.py <this file>
#include "CCCreature.h"
#include "Math/Vector4f.h"
#include "Math/Matrix4x4f.h"
#include "Physics/PhysicsActor.h"
#include "CAppearance.h"

// FUNCTION: 0x006A6FF0
void CCCreature::UpdateCoarseSelectionActor()
{
    Physics::PhysicsActor* actor = FindCoarseSelectionActor();
    if (actor == 0)
    {
        CreateCoarseSelectionActor();
        return;
    }
    Math::Vector4f pos(position.x, position.y, position.z, 1.0f);
    if (IsDead())
    {
        pos.z = pos.z - GetHeight(0);
    }
    else
    {
        float r = appearance->radius;
        if (GetHeight(0) >= r * 2.0f)
            pos.z = (float)(pos.z - appearance->radius * 1.600000023841858);
        else
            pos.z = (float)(pos.z - appearance->radius * 1.7999999523162842);
    }
    Math::Matrix4x4f m = Math::Matrix4x4f::TranslationFromVector4(pos);
    actor->SetGlobalPose(m.Floats());
}