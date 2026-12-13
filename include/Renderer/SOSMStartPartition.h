#pragma once
#include "Renderer/ISubmissionOperation.h"

namespace Renderer
{
class SOSMStartPartition : public ISubmissionOperation
{
  public:
    SOSMStartPartition(int partition);
    virtual void Execute(ECBase::ECDynArray<Graphics::IRenderableNode *> *nodes);
    virtual int Get()
    {
        return 7;
    }
    int partition;
};
} // namespace Renderer
