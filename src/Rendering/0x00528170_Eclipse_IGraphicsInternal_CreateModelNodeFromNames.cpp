#include "Eclipse/IGraphicsInternal.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Stub.h"
#include <windows.h>

extern unsigned int g_streamingThreadId;

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId();
}

namespace Multithreading {
DWORD GetCurrentThreadId();
}

template<> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;

// FUNCTION: 0x00528170
void* Eclipse::IGraphicsInternal::CreateModelNodeFromNames(void* names, void* a2, int a3, int a4, int a5)
{
    ECBase::ECDynArray<ECBase::ECString>* nameList = (ECBase::ECDynArray<ECBase::ECString>*)names;
    if (Stub::ReturnFalse()) {
        ECBase::ECString combined;
        for (unsigned int i = 0; i < nameList->size(); ++i) {
            combined = ((combined + L"[") + (*nameList)[i]) + L"] ";
        }
    }
    void* result;
    if (g_streamingThreadId != (unsigned int)-1 && Multithreading::GetCurrentThreadId() == g_streamingThreadId) {
        GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
        result = mgr->CreateMergeObjectDirect(
            names, a2, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), a3, a4, a5);
    } else {
        GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
        result = mgr->CreateMergeObject(
            names, *(const ECBase::ECString*)a2, a3, a4, a5);
    }
    return result;
}
