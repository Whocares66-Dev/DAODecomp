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
class ADIncludesSemanticAffinity : public Renderer::IAffinityDirective {
public:
    virtual bool Matches(void* node);  // override slot 1, matched, 0x0046E380
    virtual void vf08();  /* override slot 2, not yet matched */
    virtual int GetKind();
    ADIncludesSemanticAffinity(const wchar_t* name);
    int affinity;  // +0x4 own, 2 files
    int cachedSlot;  // +0x8 own, 2 files
    bool cachedResult;  // +0xC own, 2 files
};
}

