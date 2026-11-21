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
}

namespace Renderer {
class ADMultiPassAffinity : public Renderer::IAffinityDirective {
public:
    ADMultiPassAffinity();
    virtual bool Matches(void* node);  // override slot 1, matched, 0x0046E670
    virtual void vf08();  /* override slot 2, not yet matched */
    virtual int GetKind();
    char unk4;
};
}

