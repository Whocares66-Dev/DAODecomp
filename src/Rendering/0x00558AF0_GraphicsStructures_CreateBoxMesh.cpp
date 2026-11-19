// Candidate for 0x00558AF0 GraphicsStructures::CreateBoxMesh. Check: python tools/daocheck.py <this file>

namespace GraphicsStructures {
void* __cdecl CreatePrimitiveMesh(void* out, int primitiveType, float* vertices, int vertexCount, unsigned short* indices, int indexCount);
void* __cdecl CreateBoxMesh(void* out);
}
extern float DAT_00BF8468[8 * 3];
extern unsigned short DAT_00BF84C8[36];

// FUNCTION: 0x00558AF0
void* __cdecl GraphicsStructures::CreateBoxMesh(void* out)
{
    volatile int tmp = 0;
    GraphicsStructures::CreatePrimitiveMesh(out, 0, DAT_00BF8468, 8, DAT_00BF84C8, 0x24);
    return out;
}
