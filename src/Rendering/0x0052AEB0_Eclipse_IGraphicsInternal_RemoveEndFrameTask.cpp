// Candidate for 0x0052AEB0 Eclipse::IGraphicsInternal::RemoveEndFrameTask.

namespace Core {
class Core {
public:
    template<class T> void VectorRemoveValue(const T& value);
};
}

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x0052AEB0
void Eclipse::IGraphicsInternal::RemoveEndFrameTask(IGameRenderOperation* task)
{
    vecRange.RemoveValue(task);
}
