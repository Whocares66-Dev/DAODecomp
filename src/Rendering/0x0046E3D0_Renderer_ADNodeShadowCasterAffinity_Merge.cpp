namespace Renderer {

class IAffinityDirective {
public:
    virtual ~IAffinityDirective();
    virtual void Matches() = 0;
    virtual void vf08() = 0;
    virtual void Merge();
    virtual int GetKind();
};

class ADNodeShadowCasterAffinity : public IAffinityDirective {
public:
    ADNodeShadowCasterAffinity(int partition);
    virtual void Matches();
    virtual void vf08();
    virtual void Merge(void* other);
    virtual int GetKind();
    unsigned unk4;
};

}

// FUNCTION: 0x0046E3D0
void Renderer::ADNodeShadowCasterAffinity::Merge(void* other) {
    Renderer::IAffinityDirective* o = (Renderer::IAffinityDirective*)other;
    if (o->GetKind() == 7)
        unk4 |= ((Renderer::ADNodeShadowCasterAffinity*)other)->unk4;
}
