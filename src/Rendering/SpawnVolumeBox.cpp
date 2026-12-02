#include "GraphicsStructures/SpawnVolumeBox.h"

#include "Math/Vector3f.h"
#define NEG(out, vv) (*(Vector3f *)(out) = -*(const Vector3f *)(vv))
#define CPY(out, vv) (*(Vector3f *)(out) = *(const Vector3f *)(vv))

extern unsigned g_randomState;

static __forceinline int RandInt()
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (g_randomState >> 16) & 0x7fff;
}

static __forceinline unsigned NextRandom(unsigned state)
{
    state = state * 0x343fd + 0x269ec3;
    g_randomState = state;
    return (state >> 16) & 0x7fff;
}

// From src/Rendering/0x0053E790_GraphicsStructures_SpawnVolumeBox_Sample.cpp
// FUNCTION: 0x0053E790
void GraphicsStructures::SpawnVolumeBox::Sample(Vector3 *outPosition, Vector3 *outNormal, bool within,
                                                bool invertNormals, bool normalsAsDirection)
{
    unsigned s1 = g_randomState * 0x343fd + 0x269ec3;
    float rx = (float)(int)(s1 >> 16 & 0x7fff) * 3.0518509447574615e-05f;
    outPosition->x = (maxX - minX) * rx + minX;
    unsigned s2 = s1 * 0x343fd + 0x269ec3;
    float ry = (float)(int)(s2 >> 16 & 0x7fff) * 3.0518509447574615e-05f;
    outPosition->y = (maxY - minY) * ry + minY;
    unsigned s3 = s2 * 0x343fd + 0x269ec3;
    float rz = (float)(int)(s3 >> 16 & 0x7fff) * 3.0518509447574615e-05f;
    outPosition->z = (maxZ - minZ) * rz + minZ;
    unsigned s4 = s3 * 0x343fd + 0x269ec3;
    unsigned r = s4 >> 16 & 0x7fff;
    if (within != 1)
    {
        switch (r % 6)
        {
        case 0:
            outPosition->x = minX;
            NEG(outNormal, Vector3::UnitX());
            break;
        case 1:
            outPosition->x = maxX;
            CPY(outNormal, Vector3::UnitX());
            break;
        case 2:
            outPosition->y = minY;
            NEG(outNormal, Vector3::UnitY());
            break;
        case 3:
            outPosition->y = maxY;
            CPY(outNormal, Vector3::UnitY());
            break;
        case 4:
            outPosition->z = minZ;
            NEG(outNormal, (Vector3 *)&Vector3f::UnitZ());
            break;
        default:
            outPosition->z = maxZ;
            CPY(outNormal, (Vector3 *)&Vector3f::UnitZ());
            break;
        }
    }
    unsigned r2 = NextRandom(s4);
    if (normalsAsDirection)
    {
        if (within == 1)
        {
            switch (r2 % 3)
            {
            case 0:
                if (outPosition->x - minX < maxX - outPosition->x)
                    NEG(outNormal, Vector3::UnitX());
                else
                    CPY(outNormal, Vector3::UnitX());
                break;
            case 1:
                if (outPosition->y - minY < maxY - outPosition->y)
                    NEG(outNormal, Vector3::UnitY());
                else
                    CPY(outNormal, Vector3::UnitY());
                break;
            default:
                if (outPosition->z - minZ < maxZ - outPosition->z)
                    NEG(outNormal, (Vector3 *)&Vector3f::UnitZ());
                else
                    CPY(outNormal, (Vector3 *)&Vector3f::UnitZ());
                break;
            }
            if (invertNormals)
                NEG(outNormal, (Vector3 *)outNormal);
        }
    }
    else
    {
        CPY(outNormal, (Vector3 *)&Vector3f::UnitZ());
    }
}
GraphicsStructures::SpawnVolumeBox *CreateSpawnVolumeBox()
{
    return new GraphicsStructures::SpawnVolumeBox;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
bool GraphicsStructures::SpawnVolume::vf04()
{
    return false;
}
