#include "GraphicsStructures/PrimitiveMesh.h"

void __cdecl operator delete(void*) throw();

// Truncating float to int through cvttss2si on the float's stack slot; the original's
// conversion is opaque to the optimizer (the constant colour is not folded).
static __forceinline int FloatToIntTruncate(float f)
{
    __asm cvttss2si eax, f
}

// The same packing as D3DDriver::D3DGraphicsDriver::PackColor 0x008699F0, inlined.
static __forceinline unsigned int PackColorARGB(float a, float r, float g, float b)
{
    int ia = FloatToIntTruncate(a);
    int ir = FloatToIntTruncate(r);
    int ig = FloatToIntTruncate(g);
    int ib = FloatToIntTruncate(b);
    return ((((ir & 0xff) | (ia << 8)) << 8 | (ig & 0xff)) << 8) | (ib & 0xff);
}

// FUNCTION: 0x00558A20
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> __cdecl GraphicsStructures::CreatePrimitiveMesh(
    int type, float* positions, int vertexCount, unsigned short* indices, int indexCount)
{
    unsigned int* colors = new unsigned int[vertexCount];
    for (int i = 0; i < vertexCount; ++i)
        colors[i] = PackColorARGB(255.0f, 255.0f, 255.0f, 255.0f);
    Multithreading::SynchSafePointer<ObjectBlueprint> result =
        BuildPrimitiveBlueprint(type, positions, colors, vertexCount, indices, indexCount);
    delete colors;
    return result;
}
