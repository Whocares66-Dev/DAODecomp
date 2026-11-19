// Candidate for 0x0046E380 Renderer::ADIncludesSemanticAffinity::Matches.

namespace Graphics {
class MaterialObjectInstance {
public:
    bool HasSemanticAffinity(int affinity);
};
}

class MaterialObjectRef {
public:
    int CallShaderSlot3();
};

class ADNodeBase {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual MaterialObjectRef* GetMaterial();
};

namespace Renderer {
class ADIncludesSemanticAffinity {
public:
    int unk0;
    int affinity;
    int cachedSlot;
    bool cachedResult;
    bool Matches(void* node);
};
}

// FUNCTION: 0x0046E380
bool Renderer::ADIncludesSemanticAffinity::Matches(void* node)
{
    bool result = false;
    MaterialObjectRef* ref = ((ADNodeBase*)node)->GetMaterial();
    if (ref != 0) {
        int v = ref->CallShaderSlot3();
        if (v != cachedSlot) {
            cachedSlot = v;
            cachedResult = ((Graphics::MaterialObjectInstance*)ref)->HasSemanticAffinity(affinity);
        }
        result = cachedResult;
    }
    return result;
}
