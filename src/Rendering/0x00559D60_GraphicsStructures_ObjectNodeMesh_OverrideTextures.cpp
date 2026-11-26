// Candidate for 0x00559D60 GraphicsStructures::ObjectNodeMesh::OverrideTextures. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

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

// FUNCTION: 0x00559D60
void GraphicsStructures::ObjectNodeMesh::OverrideTextures(void* name)
{
    material150->ApplyLightmapTexture(name);
}
