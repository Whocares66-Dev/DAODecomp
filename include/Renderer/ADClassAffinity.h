#pragma once
#include "Renderer/IAffinityDirective.h"

namespace Renderer
{
class ADClassAffinity : public IAffinityDirective
{
  public:
    virtual bool Matches(void *node);
    virtual bool vf08();
    virtual void Merge(void *other);
    virtual int GetKind();
    unsigned int unk4;
    union {
        unsigned long long mask;
        struct
        {
            unsigned int maskLow;
            unsigned int maskHigh;
        };
    };
};
} // namespace Renderer
