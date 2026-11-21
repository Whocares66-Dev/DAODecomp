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
class ADNoShadowCastAffinity : public IAffinityDirective {
public:
    virtual bool Matches(void* node) const;
    virtual void vf08();
    virtual void GetKind();
};
}
