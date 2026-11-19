// Candidate for 0x00559D70 GraphicsStructures::ObjectNodeMesh::SetLightmapOffsetAndScale. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetLightmapOffsetAndScale(void* value);
};
}

namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    int pad0[0x150 / 4];
    Graphics::MaterialObjectInstance* material150;
    void SetLightmapOffsetAndScale(void* vec4);
};
}

// FUNCTION: 0x00559D70
void GraphicsStructures::ObjectNodeMesh::SetLightmapOffsetAndScale(void* vec4)
{
    material150->SetLightmapOffsetAndScale(vec4);
}
