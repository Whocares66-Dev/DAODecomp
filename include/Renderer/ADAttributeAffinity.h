#pragma once

namespace Renderer {
class IAffinityDirective {
public:
    virtual ~IAffinityDirective();
    virtual bool Matches(void* node) = 0;
    virtual void vf08() = 0;
    virtual void Merge(void* other);
    virtual int GetKind();
};

class ADAttributeAffinity : public IAffinityDirective {
public:
    virtual bool Matches(void* node);
    virtual void vf08();
    virtual void Merge(void* other);
    virtual int GetKind();
    unsigned int unk4;
};
}
