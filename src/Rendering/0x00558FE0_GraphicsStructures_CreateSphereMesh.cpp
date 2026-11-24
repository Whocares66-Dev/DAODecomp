// Candidate for 0x00558FE0 GraphicsStructures::CreateSphereMesh.

#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
namespace Multithreading {
}

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};


class GraphicsStructures {
public:
    __declspec(noalias) static void __cdecl BuildSphereMesh(void* centre, float radius, int slices, float** outVertices, int* outVertexCount, unsigned short** outIndices, int* outIndexCount);
    static Multithreading::SynchSafePointer<void> __cdecl CreatePrimitiveMesh(int primitiveType, float* vertices, int vertexCount, unsigned short* indices, int indexCount);
    static Multithreading::SynchSafePointer<void> __cdecl CreateSphereMesh();
};

extern int g_primitiveSegments;


#pragma optimize("y", off)
// FUNCTION: 0x00558FE0
Multithreading::SynchSafePointer<void> __cdecl GraphicsStructures::CreateSphereMesh()
{
    Vec4 centre;
    centre.x = 0.0f;
    centre.y = 0.0f;
    centre.z = 0.0f;
    float* vertices = 0;
    unsigned short* indices = 0;
    int vertexCount = 0;
    int indexCount = 0;
    BuildSphereMesh(&centre, 1.0f, g_primitiveSegments, &vertices, &vertexCount, &indices, &indexCount);
    Multithreading::SynchSafePointer<void> result(0);
    result = CreatePrimitiveMesh(0, vertices, vertexCount, indices, indexCount);
    ::operator delete(vertices);
    ::operator delete(indices);
    return result;
}
