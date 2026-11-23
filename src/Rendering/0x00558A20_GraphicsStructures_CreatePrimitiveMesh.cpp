#include <dao_x87.h>
#include <xmmintrin.h>
#include "Math/Vector4f.h"
#include "GraphicsStructures/PrimitiveMesh.h"

void __cdecl operator delete(void*) throw();

static __forceinline unsigned int TestPack(float a, float r, float g, float b)
{
    int ia = DAO_FloatToInt(a);
    int ir = DAO_FloatToInt(r);
    int ig = DAO_FloatToInt(g);
    int ib = DAO_FloatToInt(b);
    return ((((ir & 0xff) | (ia << 8)) << 8 | (ig & 0xff)) << 8) | (ib & 0xff);
}

// FUNCTION: 0x00558A20
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> __cdecl GraphicsStructures::CreatePrimitiveMesh(
    int type, float* positions, int vertexCount, unsigned short* indices, int indexCount)
{
    unsigned int* colors = new unsigned int[vertexCount];
    for (int i = 0; i < vertexCount; ++i)
        colors[i] = TestPack(255.0f, 255.0f, 255.0f, 255.0f);
    Multithreading::SynchSafePointer<ObjectBlueprint> result =
        BuildPrimitiveBlueprint(type, positions, colors, vertexCount, indices, indexCount);
    delete colors;
    return result;
}
