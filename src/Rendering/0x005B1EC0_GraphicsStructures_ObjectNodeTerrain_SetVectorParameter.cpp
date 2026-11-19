namespace Graphics {
class MaterialObjectInstance {
public:
    void SetParameter(unsigned int name, void* vector, int unk);
};
}

namespace GraphicsStructures {
class ObjectNodeTerrain {
public:
    bool SetVectorParameter(unsigned int name, void* vector);
};
}

// FUNCTION: 0x005B1EC0
bool GraphicsStructures::ObjectNodeTerrain::SetVectorParameter(unsigned int name, void* vector)
{
    Graphics::MaterialObjectInstance* owner = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (owner == 0)
        return false;
    owner->SetParameter(name, vector, 0);
    return true;
}
