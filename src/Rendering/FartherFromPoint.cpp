#include <SpeedTree/FartherFromPoint.h>
#include <xmmintrin.h>
#include "GraphicsStructures/SpeedTreeInstance.h" // verified class header (tools/adopt.py)

using namespace SpeedTree;

// From src/Rendering/0x0052D530_SpeedTree_FartherFromPoint_operator.cpp
// FUNCTION: 0x0052D530
int FartherFromPoint::operator()(const GraphicsStructures::SpeedTreeInstance *a,
                                 const GraphicsStructures::SpeedTreeInstance *b)
{
    Math::Vector4f point(x, y, z);
    Math::Vector4f deltaA;
    deltaA.v = _mm_sub_ps(a->position.v, point.v);
    Math::Vector4f deltaB;
    deltaB.v = _mm_sub_ps(b->position.v, point.v);
    float ay = deltaA.y;
    float ax = deltaA.x;
    float az = deltaA.z;
    float by = deltaB.y;
    float bx = deltaB.x;
    float bz = deltaB.z;
    float distanceB = by * by + bx * bx + bz * bz;
    float distanceA = ay * ay + ax * ax + az * az;
    if (distanceA > distanceB)
    {
        return 1;
    }
    return 0;
}
