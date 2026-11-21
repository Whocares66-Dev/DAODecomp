#pragma once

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
    union {
        unsigned long long mask;
        struct { unsigned int unk8; unsigned int unkC; };
    };
};
}
