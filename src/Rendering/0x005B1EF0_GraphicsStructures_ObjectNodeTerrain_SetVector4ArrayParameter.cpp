namespace Graphics {
struct MaterialObjectInstance {
    void SetVector4ArrayParameter(void* name, void* value, bool byReference);
};
}

namespace GraphicsStructures {
struct ObjectNodeTerrain {
    bool SetVector4ArrayParameter(unsigned int name, void* array);
};
}

// FUNCTION: 0x005B1EF0
bool GraphicsStructures::ObjectNodeTerrain::SetVector4ArrayParameter(unsigned int name, void* array)
{
    Graphics::MaterialObjectInstance* inst = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (inst == 0) {
        return false;
    }
    inst->SetVector4ArrayParameter((void*)name, array, false);
    return true;
}
