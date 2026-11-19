namespace std {
struct wstring {
    int pad0[6];
};
}

namespace ECBase {
class ECString {
public:
    char EqualsNoCase(void* other);
};
}

class MaterialObjectRef {
public:
    void* GetName();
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
class IAffinityDirective {
public:
    virtual ~IAffinityDirective() {}
};

class ADMaterialNameAffinity : public IAffinityDirective {
public:
    std::wstring name;
    bool Matches(void* node);
    virtual ~ADMaterialNameAffinity();
};
}

// FUNCTION: 0x0046E320
bool Renderer::ADMaterialNameAffinity::Matches(void* node)
{
    char r = ((ECBase::ECString*)((ADNodeBase*)node)->GetMaterial()->GetName())->EqualsNoCase(&name);
    if (r == 1) return true;
    return false;
}
