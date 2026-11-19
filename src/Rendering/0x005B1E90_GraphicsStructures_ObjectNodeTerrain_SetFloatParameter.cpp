// Candidate for 0x005B1E90 GraphicsStructures::ObjectNodeTerrain::SetFloatParameter.

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetFloatParameter(void* name, float* value, bool flag);
};
}

namespace GraphicsStructures {
class ObjectNodeTerrain {
public:
    bool SetFloatParameter(unsigned int name, float value);
};
}

namespace GraphicsStructures {
struct ObjectNodeTerrainLayout {
    char pad0[0x150];
    Graphics::MaterialObjectInstance* materialInstance;
};
}

// FUNCTION: 0x005B1E90
bool GraphicsStructures::ObjectNodeTerrain::SetFloatParameter(unsigned int name, float value)
{
    GraphicsStructures::ObjectNodeTerrainLayout* t =
        (GraphicsStructures::ObjectNodeTerrainLayout*)((char*)this - 0x180);
    if (t->materialInstance == 0)
        return false;
    t->materialInstance->SetFloatParameter((void*)name, &value, false);
    return true;
}
