namespace Graphics {
class MaterialObject {
public:
    void* FindVector4ArrayParameter(const void* name);
};
}

namespace GraphicsStructures {
namespace Morph {
class NodeInfo {
public:
    int pad0[8];
    Graphics::MaterialObject* material;   // +0x20

    void* FindVector4ArrayParameter(const void* name);
};
}
}

namespace GraphicsStructures {
namespace Morph {
// FUNCTION: 0x00569090
void* NodeInfo::FindVector4ArrayParameter(const void* name)
{
    if (material == 0)
        return 0;
    return material->FindVector4ArrayParameter(name);
}
}
}
