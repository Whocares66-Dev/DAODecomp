#include "Pathfinding/Grid.h"
#include <intrin.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include "Math/Vector3.h"
#include "Pathfinding/MapAbstraction.h"

#pragma intrinsic(_ReadWriteBarrier)

extern float DAT_00C4C0D0;

float Pathfinding::Grid::s_defaultCellSize = 0.75f;

// From src/AI/0x00A455A0_Pathfinding_Grid_CanStepOnto.cpp
// FUNCTION: 0x00A455A0
bool Pathfinding::Grid::CanStepOnto(unsigned row, unsigned column)
{
    unsigned char kind = CellKind(row, column);
    return kind < 8;
}

#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/IPhysicsScene.h"
#include "Math/CollisionOutputParameter.h"
#include "GraphicsStructures/Object.h"
#include "ECBase/ECDynArray.h"

extern Eclipse::IGraphicsInternal *g_graphics;

extern Math::CollisionOutputParameter g_collisionOutputParameter;

__forceinline Math::CollisionOutputParameter &HitAt(ECBase::ECDynArray<Math::CollisionOutputParameter> &hits,
                                                    unsigned int i)
{
    if (i < hits.InlineSize())
        return hits.CheckedAt(i);
    return g_collisionOutputParameter;
}
__forceinline bool HitBit(const Math::CollisionOutputParameter &h, int bit)
{
    return (unsigned char)((unsigned)h.collisionMask >> bit) & 1;
}

struct __declspec(align(16)) AlignedPoint
{
    Vector3 point;
    __forceinline explicit AlignedPoint(Vector3 &source)
    {
        point.CopyXYZ(&source);
    }
};

float Pathfinding::Grid::s_infinityClear;
