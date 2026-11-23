#pragma once

// The factory supplies private base names; resolve them to the canonical type.
#ifdef IAffinityDirective
#pragma push_macro("IAffinityDirective")
#undef IAffinityDirective
#include "Renderer/IAffinityDirective.h"
namespace Renderer {
typedef IAffinityDirective IAffinityDirective_ADNodeInvisibleShadowCasterAffinity;
}
#pragma pop_macro("IAffinityDirective")
#else
#include "Renderer/IAffinityDirective.h"
#endif

namespace Renderer {
class ADNodeShadowCasterAffinity : public IAffinityDirective {
public:
    ADNodeShadowCasterAffinity(int partition);
    virtual bool Matches(void* node) {
        return static_cast<const ADNodeShadowCasterAffinity*>(this)->Matches(node);
    }
    bool Matches(void* node) const;
    virtual void vf08();
    virtual void Merge(void* other);
    virtual int GetKind();
    unsigned unk4;
};

class ADNodeInvisibleShadowCasterAffinity : public ADNodeShadowCasterAffinity {
public:
    ADNodeInvisibleShadowCasterAffinity(int partition);
    virtual bool Matches(void* node) {
        return static_cast<const ADNodeInvisibleShadowCasterAffinity*>(this)->Matches(node);
    }
    bool Matches(void* node) const;
    virtual void vf08();
    virtual void Merge(void* other);
    virtual int GetKind();
};
}
