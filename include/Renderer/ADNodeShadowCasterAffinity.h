#pragma once
#include "Renderer/IAffinityDirective.h"

namespace Renderer {

#ifdef IAffinityDirective
// CreateAffinityDirective includes the canonical base under the attribute
// affinity name and supplies a destructor for each legacy base name.
class IAffinityDirective_ADNodeShadowCasterAffinity : public IAffinityDirective_ADAttributeAffinity {
public:
    virtual ~IAffinityDirective_ADNodeShadowCasterAffinity();
};
#endif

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
}
