// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxLoader.h"
#include "gfx/GFxLoaderImpl.h"
#include <new>

// GFxLoaderImpl's destructor on the SDK's class (gfx/GFxLoaderImpl.h). The game's destructor body is a separate
// function, 0x009135F0 (it abandons the pending load tasks: it gets the task manager, state 0x16, and walks the load
// process list under the lock). The SDK header has no such member, so it is called as the unnamed function it is
// and is not decompiled yet.

void __fastcall FUN_009135F0(GFxLoaderImpl* loader);

// FUNCTION: 0x00914340
GFxLoaderImpl::~GFxLoaderImpl()
{
    FUN_009135F0(this);
}

// FUNCTION: 0x009143A0 [thunk]:GFxLoaderImpl::`vector deleting destructor'
// FUNCTION: 0x009143B0 [thunk]:GFxLoaderImpl::`vector deleting destructor'

// From src/ThirdParty_Scaleform/0x009135F0_FUN_009135F0.cpp
// FUNCTION: 0x009135F0
void GFxLoaderImpl::CancelLoading()
{
    GPtr<GFxTaskManager> ptm = pSharedState->GetTaskManager();
    if (!ptm)
        return;

    GLock::Locker guard(&LoadProcessesLock);
    GFxLoadProcessNode* pnode = LoadProcesses.GetFirst();
    while (!LoadProcesses.IsNull(pnode))
    {
        LoadProcesses.Remove(pnode);
        ptm->AbandonTask(pnode->pTask);
        delete pnode;
        pnode = LoadProcesses.GetFirst();
    }
}

// From src/ThirdParty_Scaleform/0x00915840_FUN_00915840.cpp
// FUNCTION: 0x009143C0 GFxLoaderImpl::GetSharedImpl
// FUNCTION: 0x00915840
GFxLoaderImpl::GFxLoaderImpl(GFxResourceLib* pownerLib)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    if (pownerLib)
        pWeakResourceLib = pownerLib->GetWeakLib();
    pSharedState = *new GFxSharedStateImpl(0);

    if (pSharedState) {
        pSharedState->SetLog(GPtr<GFxLog>(*new GFxLog));
        pSharedState->SetImageCreator(GPtr<GFxImageCreator>(*new GFxImageCreator));
        pSharedState->SetFontPackParams(0);
        pSharedState->SetFontCacheManager(GPtr<GFxFontCacheManager>(*new GFxFontCacheManager(true)));
        pSharedState->SetTextClipboard(GPtr<GFxTextClipboard>(*new GFxTextClipboard));
        pSharedState->SetTextKeyMap(GPtr<GFxTextKeyMap>(*(new GFxTextKeyMap)->InitWindowsKeyMap()));
    }
}
