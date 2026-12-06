#include "PCH/GraphicsPCH.h"
#include "Physics/PhysicsObject.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "Graphics/IRenderableNode.h"

extern float g_treeLodDistances;
extern float g_treeLodDistance1;
extern float g_treeLodDistance2;
extern float g_treeLodDistance3;

extern "C"
{
    __int64 __cdecl _time64(__int64 *timer);
    void __cdecl srand(unsigned int seed);
    int __cdecl rand();
}

// From
// src/Rendering/0x0052E260_GraphicsStructures_SpeedTreeInstance_SetLodDistances.cpp
// FUNCTION: 0x0052E260
void GraphicsStructures::SpeedTreeInstance::SetLodDistances()
{
    static const float s_maxLodSize = 30.0f;
    static const double s_sizeRange = 28.0;
    static const float s_nearDistanceScaleByDrawDistance[4] = {1.0f, 1.5f, 2.0f, 0.001f};
    static const float s_farDistanceScaleByDrawDistance[4] = {1.0f, 1.5f, 2.0f, 0.004f};

    float fVar1 = size;
    float local8 = (fVar1 > 2.0f) ? fVar1 : 2.0f;
    if (local8 < 30.0)
    {
        if (!(fVar1 > 2.0f))
        {
            fVar1 = 2.0f;
        }
    }
    else
    {
        fVar1 = s_maxLodSize;
    }
    float t = (float)(((double)fVar1 - 2.0) / s_sizeRange);
    float nearLerp = (g_treeLodDistance1 - g_treeLodDistances) * t + g_treeLodDistances;
    float nearD = nearLerp * s_nearDistanceScaleByDrawDistance[drawDistanceStep];
    float farLerp = (g_treeLodDistance3 - g_treeLodDistance2) * t + g_treeLodDistance2;
    float farD = farLerp * s_farDistanceScaleByDrawDistance[drawDistanceStep];
    nearDistanceSquared = nearD * nearD;
    farDistanceSquared = farD * farD;
}

// From
// src/Rendering/0x005313C0_GraphicsStructures_SpeedTreeInstance_SetDrawDistance.cpp
// FUNCTION: 0x005313C0
void GraphicsStructures::SpeedTreeInstance::SetDrawDistance(int step)
{
    drawDistanceStep = static_cast<unsigned char>(step);
    SetLodDistances();
}

// From
// src/Rendering/0x00531870_GraphicsStructures_SpeedTreeInstance_SetScale.cpp
// FUNCTION: 0x00531870
void GraphicsStructures::SpeedTreeInstance::SetScale(float s)
{
    scale = s;
    if (physicsActor != 0)
    {
        physicsObject->ReleaseActor(physicsActor);
        SimulatableNode *node = simulatableNode;
        if (node != 0)
        {
            delete node;
        }
        physicsActor = 0;
        simulatableNode = 0;
        CreatePhysicsActor();
    }
    UpdateBoundingSphere();
    SetLodDistances();
    UpdateYawVector();
}

// From
// src/Rendering/0x00531D00_GraphicsStructures_SpeedTreeInstance_SpeedTreeInstance.cpp
// FUNCTION: 0x00531D00
GraphicsStructures::SpeedTreeInstance::SpeedTreeInstance(SpeedTreeModel *m, int id)
    : model(m), flags(3), serial(id), ownedBuffer(0), yaw(0), scale(1), windMatrixOffset(0), drawBillboard(0),
      billboardFade(1), lod(0), branchLod(0), frondLod(0), physicsObject(0), physicsActor(0), simulatableNode(0),
      billboardId(0xffff)
{
    reinterpret_cast<Graphics::IRenderableNode::Head *>(field120)->Graphics::IRenderableNode::Head::Head();
    unsigned int counter = s_windCounter;
    slotIndex = counter % 5;
    (volatile float &)tint.x = 1.0;
    tint.y = 1.0;
    s_windCounter = counter + 1;
    tint.z = 1.0;
    tint.w = 1.0;
    tintFrond.x = 1.0;
    tintFrond.y = 1.0;
    tintFrond.z = 1.0;
    tintFrond.w = 1.0;
    tintLeaf.x = 1.0;
    tintLeaf.y = 1.0;
    tintLeaf.z = 1.0;
    tintLeaf.w = 1.0;
    srand((unsigned int)_time64(0));
    windMatrixOffset = (float)(rand() % 10) / 10.0;
    SetDrawDistance(0);
    UpdateYawVector();
}
