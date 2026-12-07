#pragma once
#include "Renderer/ISubmissionOperation.h"
#include "Graphics/MaterialObjectManager.h"
namespace Graphics { class IRenderableNode; }

namespace Renderer
{
class SOMaterialObjectInstanceOverride : public ISubmissionOperation
{
  public:
    Graphics::MaterialObjectInstance *instanceOverride;
    bool enabled;
    SOMaterialObjectInstanceOverride(const wchar_t *materialObject, const wchar_t *unused, const wchar_t *semantic);
    virtual ~SOMaterialObjectInstanceOverride();
    virtual void ExecuteOnObject(Graphics::IRenderableNode *object);
    virtual int Get()
    {
        return 4;
    }
};
} // namespace Renderer
