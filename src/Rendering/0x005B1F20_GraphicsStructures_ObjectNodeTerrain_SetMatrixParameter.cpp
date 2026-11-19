namespace Graphics {
class MaterialObjectInstance {
public:
    void SetMatrixParameter(unsigned int name, void* matrix, bool flag);
};
}

namespace GraphicsStructures {
class ObjectNodeTerrain {
public:
    bool SetMatrixParameter(unsigned int name, void* matrix);
};
}

// FUNCTION: 0x005B1F20
bool GraphicsStructures::ObjectNodeTerrain::SetMatrixParameter(unsigned int name, void* matrix)
{
    Graphics::MaterialObjectInstance* obj = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (obj == 0) {
        return false;
    }
    obj->SetMatrixParameter(name, matrix, false);
    return true;
}
