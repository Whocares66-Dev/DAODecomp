#pragma once
#include "Renderer/IAffinityDirective.h"

#ifdef ADNodeShadowCasterAffinity
// CreateAffinityDirective renames the base here and includes it again later.
#pragma push_macro("ADNodeShadowCasterAffinity")
#pragma push_macro("IAffinityDirective")
#undef ADNodeShadowCasterAffinity
#undef IAffinityDirective
#define IAffinityDirective IAffinityDirective_ADNodeShadowCasterAffinity
#include "Renderer/ADNodeShadowCasterAffinity.h"
#pragma pop_macro("IAffinityDirective")
namespace Renderer {
class IAffinityDirective_ADNodeInvisibleShadowCasterAffinity : public IAffinityDirective_ADAttributeAffinity {
public:
    virtual ~IAffinityDirective_ADNodeInvisibleShadowCasterAffinity();
};
typedef ADNodeShadowCasterAffinity ADInvisibleShadowCasterBase;
}
#pragma pop_macro("ADNodeShadowCasterAffinity")
#else
#include "Renderer/ADNodeShadowCasterAffinity.h"
#endif

namespace Renderer {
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
