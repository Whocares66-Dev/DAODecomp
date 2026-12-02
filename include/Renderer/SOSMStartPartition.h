#pragma once
#include "Renderer/ISubmissionOperation.h"

namespace Renderer
{
class SOSMStartPartition : public ISubmissionOperation
{
  public:
    SOSMStartPartition(int partition);
    virtual void Execute(void *objects);
    virtual int Get() { return 7; }
    union {
        int partition;
        void *unk0C;
    };
};
} // namespace Renderer
