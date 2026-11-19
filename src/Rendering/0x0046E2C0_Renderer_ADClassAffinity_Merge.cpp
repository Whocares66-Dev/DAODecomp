namespace Renderer {
class IAffinityDirective {
public:
    virtual ~IAffinityDirective();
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
    unsigned int unk8;
    unsigned int unkC;
};
}

// FUNCTION: 0x0046E2C0
void Renderer::ADClassAffinity::Merge(void* other)
{
    Renderer::IAffinityDirective* p = (Renderer::IAffinityDirective*)other;
    if (p->GetKind() == 1) {
        unk8 |= ((Renderer::ADClassAffinity*)other)->unk8;
        unkC |= ((Renderer::ADClassAffinity*)other)->unkC;
    }
}
