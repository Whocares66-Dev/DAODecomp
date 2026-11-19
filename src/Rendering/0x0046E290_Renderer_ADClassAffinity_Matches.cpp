namespace Graphics {
class MaterialObjectInstance {
public:
    unsigned long long GetCategories();
};
}

namespace Renderer {
class IAffinityDirective {
public:
    virtual ~IAffinityDirective() {}
    virtual bool Matches(void* node) = 0;
    virtual void vf08() = 0;
    virtual void Merge(void* other);
    virtual int GetKind();
};

class ADClassAffinity : public IAffinityDirective {
public:
    virtual bool Matches(void* node);
    virtual void vf08();
    virtual void Merge(void* other);
    virtual int GetKind();
    unsigned int unk4;
    unsigned long long mask;
};
}

class ADNodeBase {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual Graphics::MaterialObjectInstance* GetMaterial();
};

// FUNCTION: 0x0046E290
bool Renderer::ADClassAffinity::Matches(void* node)
{
    Graphics::MaterialObjectInstance* m = ((ADNodeBase*)node)->GetMaterial();
    if (m != 0) {
        if ((m->GetCategories() & mask) != 0)
            return true;
    }
    return false;
}
