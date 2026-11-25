#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x0052AED0
void Eclipse::IGraphicsInternal::AddEndFrameTask(IGameRenderOperation* task)
{
    vecRange.push_back(task);
}
