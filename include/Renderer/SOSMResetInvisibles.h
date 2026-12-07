#pragma once
#include "Renderer/ISubmissionOperation.h"
namespace Graphics { class IRenderableNode; }

namespace Renderer
{
class SOSMResetInvisibles : public ISubmissionOperation
{
  public:
    SOSMResetInvisibles();
    virtual void ExecuteOnObject(Graphics::IRenderableNode *object);
    virtual int Get();
};
} // namespace Renderer
