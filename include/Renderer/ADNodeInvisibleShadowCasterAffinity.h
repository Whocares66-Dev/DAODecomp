#pragma once

namespace Renderer {
class IAffinityDirective {
public:
    virtual ~IAffinityDirective();
    virtual bool Matches(void* node) const = 0;
    virtual void vf08() = 0;
    virtual void Merge();
    virtual void GetKind();
};

class ADNodeShadowCasterAffinity : public IAffinityDirective {
public:
    ADNodeShadowCasterAffinity(int partition);
    virtual bool Matches(void* node) const;
    virtual void vf08();
    virtual void Merge();
    virtual void GetKind();
    unsigned unk4;
};

class ADNodeInvisibleShadowCasterAffinity : public ADNodeShadowCasterAffinity {
public:
    ADNodeInvisibleShadowCasterAffinity(int partition);
    virtual bool Matches(void* node) const;
    virtual void vf08();
    virtual void Merge();
    virtual void GetKind();
};
}
