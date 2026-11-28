#pragma once
#include "Renderer/ISubmissionOperation.h"

namespace Renderer
{
class SOSMResetInvisibles : public ISubmissionOperation
{
  public:
    SOSMResetInvisibles();
    virtual void ExecuteOnObject(void *object);
    virtual int Get();
};
} // namespace Renderer
