// best attempt, score 4 (0 = match), Claude Haiku: NAME: 0x0046E700 library name Renderer::IAffinityDirective::scalar deleting destructor cannot be right for this class's slot 0 because the derived class (ADNodeInvisibleShadowCasterAffinity) has no destructor of its own; the compiler generates an implicit one whose code is folded to 0x46E700. Bytes: 0 of 25 differ (MATCH in bytes). Candidate: derived ctor calls ADNodeShadowCasterAffinity(int) then sets vftable; class with virtuals Matches/vf08/Merge/GetKind in slot order.
// Candidate for 0x0046E720 Renderer::ADNodeInvisibleShadowCasterAffinity::ADNodeInvisibleShadowCasterAffinity. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {

class IAffinityDirective {
public:
    virtual ~IAffinityDirective();
    virtual void Matches() = 0;
    virtual void vf08() = 0;
    virtual void Merge();
    virtual void GetKind();
};

class ADNodeShadowCasterAffinity : public IAffinityDirective {
public:
    ADNodeShadowCasterAffinity(int partition);
    virtual void Matches();
    virtual void vf08();
    virtual void Merge();
    virtual void GetKind();
};

class ADNodeInvisibleShadowCasterAffinity : public ADNodeShadowCasterAffinity {
public:
    ADNodeInvisibleShadowCasterAffinity(int partition);
    virtual void Matches();
    virtual void vf08();
    virtual void Merge();
    virtual void GetKind();
};

// FUNCTION: 0x0046E720
ADNodeInvisibleShadowCasterAffinity::ADNodeInvisibleShadowCasterAffinity(int partition)
    : ADNodeShadowCasterAffinity(partition) {}

}
