#include "GraphicsStructures/ConstructMergeObjectTask.h"  // verified class header (tools/adopt.py)
// Keep this header's independent shared-type declarations separate.
#define wstring ThreadManagerWString
#define ECDynArray ThreadManagerDynArray
#define Task ThreadManagerTask
#include "Multithreading/ThreadManager.h"  // verified class header (tools/adopt.py)
#undef Task
#undef ECDynArray
#undef wstring
namespace Multithreading {
unsigned int GetCurrentThreadId();

}

namespace ECMemory {
unsigned int GetCurrentPoolId();
}

namespace Stub {
int ReturnMaxInt();
}

extern unsigned int g_graphicsThreadId;

namespace GraphicsStructures {
namespace Graphics {
class IGraphicsStructuresManager {
public:
};
}

class GraphicsStructuresManager : public Graphics::IGraphicsStructuresManager {
public:
    virtual ~GraphicsStructuresManager();
    virtual void GetMemoryFootprint(unsigned int *a, unsigned int *b);
    virtual void * CreateObjectFromArgs(void*name, void*name2, int a, int b, int c, void*name3, void*variant);
    virtual void * CreateObject(void*objectParams);
    virtual void * CreateObjectDirect(void*name, void*objectName, int a3, int pool, int w1, int w2, int w3, void*replaceNode, void*variant, void*lightmaps);
    virtual void * CreateCrustObject(void*name, void*name2, int a3, int a4, int a5, int a6);
    virtual void * CreateCrustObjectDirect(void*name, void*effectName, void*target, int a4, int pool, int w1, int w2, int w3);
    virtual void * CreatePolygonObject(void*points, unsigned int count, int a, int b);
    virtual void RegisterObject(void*object);
    virtual void UnregisterObject(void*object);
    virtual void * FindByName(void*name);
    virtual void * CreateMergeObject(void*a, void*b, int c, int d, int e);
    virtual void * CreateMergeObjectDirect(void*partNames, void*objectName, int a3, int pool, int w1, int w2, int w3);
};
}

// FUNCTION: 0x005771B0
void * GraphicsStructures::GraphicsStructuresManager::CreateMergeObject(void* a, void* b, int c, int d, int e)
{
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId) {
        static Multithreading::Event s_doneEvent(0, 0);
        static ConstructMergeObjectTask s_task;
        s_doneEvent.Reset();
        s_task.Reset(&s_doneEvent, *(const ECBase::ECDynArray<ECBase::ECString>*)a, *(const std::wstring*)b, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), c, d, e);
        ((Multithreading::ThreadManager*)Multithreading::ThreadManager::Get())->QueueTask((Multithreading::ThreadManagerTask*)&s_task, 0);
        s_doneEvent.Wait(0xffffffff);
        return (void*)s_task.unk18;
    }
    return this->CreateMergeObjectDirect(a, b, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), c, d, e);
}
