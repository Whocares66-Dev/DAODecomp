
namespace GraphicsStructures {
void* __cdecl CreatePrimitiveMesh(void* out, int primitiveType, float* vertices, int vertexCount, unsigned short* indices, int indexCount);
void* __cdecl CreateBoxMesh(void* out);
}
extern float DAT_00BF8468[8 * 3];
extern unsigned short DAT_00BF84C8[36];

namespace GraphicsStructures {
extern unsigned int s_frameStamp;
void AdvanceFrameStamp();
}

namespace Graphics {
class MaterialObjectInstance {
public:
    void ApplyLightmapTexture(void* name);  // 0x004F64C0
};
}

namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    int pad0[0x150 / 4];
    Graphics::MaterialObjectInstance* material150;  // +0x150
    void OverrideTextures(void* name);
};
}

// From src/Rendering/0x00558AF0_GraphicsStructures_CreateBoxMesh.cpp
// FUNCTION: 0x00558AF0
void* __cdecl GraphicsStructures::CreateBoxMesh(void* out)
{
    volatile int tmp = 0;
    GraphicsStructures::CreatePrimitiveMesh(out, 0, DAT_00BF8468, 8, DAT_00BF84C8, 0x24);
    return out;
}

// From src/Rendering/0x00559D40_GraphicsStructures_AdvanceFrameStamp.cpp
// FUNCTION: 0x00559D40
void GraphicsStructures::AdvanceFrameStamp()
{
    unsigned int v = (s_frameStamp + 1) & 0xffff;
    if (v == 0) {
        *(unsigned short*)&s_frameStamp = 1;
        return;
    }
    *(unsigned short*)&s_frameStamp = (unsigned short)v;
}

// From src/Rendering/0x00559D60_GraphicsStructures_ObjectNodeMesh_OverrideTextures.cpp
// FUNCTION: 0x00559D60
void GraphicsStructures::ObjectNodeMesh::OverrideTextures(void* name)
{
    material150->ApplyLightmapTexture(name);
}
