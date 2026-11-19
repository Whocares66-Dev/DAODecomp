// Candidate for 0x0046E9F0 Renderer::ADAttributeAffinity::Matches. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class IAffinityDirective {
public:
    virtual ~IAffinityDirective();
    virtual bool Matches(void* node) = 0;
    virtual void vf08() = 0;
    virtual void Merge();
    virtual void GetKind();
};

class ADAttributeAffinity : public IAffinityDirective {
public:
    virtual bool Matches(void* node);
    virtual void vf08();
    virtual void Merge();
    virtual void GetKind();
    unsigned int unk4;
};
}

// FUNCTION: 0x0046E9F0
bool Renderer::ADAttributeAffinity::Matches(void* node)
{
    return (unk4 & *(unsigned int*)((char*)node + 0x24)) ? true : false;
}
