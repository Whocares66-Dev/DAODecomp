#pragma once
#include "Renderer/ISubmissionOperation.h"

namespace Renderer
{
class SOSMBindBackbuffer : public ISubmissionOperation
{
  public:
    virtual void Execute(
        ECBase::ECDynArray<Graphics::IRenderableNode *> *nodes); // override slot 1, matched, 0x0046F600
    SOSMBindBackbuffer();
    virtual int Get();
};
} // namespace Renderer
