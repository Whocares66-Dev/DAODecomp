#pragma once

#include <windows.h>

namespace Renderer {
class IAffinityDirective {
public:
    virtual ~IAffinityDirective();
    virtual bool Matches(void* node) = 0;
    virtual void vf08() = 0;
    virtual void Merge();
    virtual int GetKind();
};
}

namespace Renderer {
class ADSemanticNameAffinity : public Renderer::IAffinityDirective {
public:
    virtual bool Matches(void* node);  // override slot 1, matched, 0x0046E350
    virtual void vf08();  /* override slot 2, not yet matched */
    ADSemanticNameAffinity(const wchar_t* name);
    virtual int GetKind();
    int unk4;  // +0x4 own, 2 files; also: ? unk4 (own, 1 files)
};
}


