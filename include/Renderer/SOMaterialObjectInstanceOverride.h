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
    SOMaterialObjectInstanceOverride(const wchar_t *materialObject, const wchar_t *unused, const wchar_t *semantic);
    virtual ~SOMaterialObjectInstanceOverride();
    virtual void ExecuteOnObject(void *object);
    virtual int Get()
    {
        return 4;
    }
};
} // namespace Renderer
