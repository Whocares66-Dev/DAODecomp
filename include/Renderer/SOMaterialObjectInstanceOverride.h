#pragma once
#include "Renderer/ISubmissionOperation.h"
#include "Graphics/MaterialObjectManager.h"

namespace Renderer
{
class SOMaterialObjectInstanceOverride : public ISubmissionOperation
{
  public:
    union {
        void *instanceOverride;
        ISubmissionOperation *subOperation;
    };
    bool enabled;
    SOMaterialObjectInstanceOverride(const ECBase::ECString *materialObject, const ECBase::ECString *unused,
                                     const ECBase::ECString *semantic);
    virtual ~SOMaterialObjectInstanceOverride();
    virtual void ExecuteOnObject(void *object);
    virtual int Get()
    {
        return 4;
    }
};
} // namespace Renderer
