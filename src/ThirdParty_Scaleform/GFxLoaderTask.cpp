// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxMovieDef.h"

// FUNCTION: 0x009142A0
GFxLoaderTask::GFxLoaderTask(GFxLoadStates *pls, TaskId id) : GFxTask(id), pLoadStates(pls)
{
    pLoadStates->pLoaderImpl->RegisterLoadProcess(this);
}

// FUNCTION: 0x00914300
GFxLoaderTask::~GFxLoaderTask()
{
    pLoadStates->pLoaderImpl->UnRegisterLoadProcess(this);
}
