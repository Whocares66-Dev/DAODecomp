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

// FUNCTION: 0x005275C0
void* Eclipse::IGraphicsInternal::CreateModelNodeFromFile(void* name, void* a2, void* a3, int a4, int a5, int a6)
{
    void* result;
    if (g_streamingThreadId != (unsigned int)-1 && Multithreading::GetCurrentThreadId() == g_streamingThreadId) {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObjectDirect(
            name, a2, (Graphics::IBaseObject*)a3, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), a4, a5, a6);
    } else {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObject(
            name, a2, (int)a3, a4, a5, a6);
    }
    if (result != 0)
        return result;
    if (g_streamingThreadId != (unsigned int)-1 && Multithreading::GetCurrentThreadId() == g_streamingThreadId) {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObjectDirect(
            (void*)&(*(const ECBase::ECString*)name + L".mmh"), a2, (Graphics::IBaseObject*)a3, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), a4, a5, a6);
    } else {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObject(
            (void*)&(*(const ECBase::ECString*)name + L".mmh"), a2, (int)a3, a4, a5, a6);
    }
    return result;
}
