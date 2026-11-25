// Candidate for 0x00527EF0 Eclipse::IGraphicsInternal::CreateModelNode.

extern int g_streamingThreadId;
extern int g_emptyString;

namespace Multithreading {
unsigned int GetCurrentThreadId();
}

namespace ECMemory {
unsigned int GetCurrentPoolId();
}

namespace Stub {
int ReturnMaxInt();
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual void slot0();
    virtual void slot1();
    virtual void* slot2(int a1, int a2, int a3, int a4, int a5, const void* s1, const void* s2);
    virtual void slot3();
    virtual void* slot4(int a1, int a2, int maxInt, unsigned int poolId, int a3, int a4, int a5,
                        const void* s1, const void* s2, int zero);
};
}

typedef void* (__thiscall *Slot4Fn)(void* self, void* a1, void* a2, int maxInt, unsigned int poolId, int a3, int a4, int a5,
                                    const void* s1, const void* s2, int zero);

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00527EF0
Graphics::IBaseObject* Eclipse::IGraphicsInternal::CreateModelNode(const ECBase::ECString& a1, const ECBase::ECString& a2, int a3, int a4, int a5)
{
    if (g_streamingThreadId != -1) {
        if (Multithreading::GetCurrentThreadId() == (unsigned int)g_streamingThreadId) {
            GraphicsStructures::GraphicsStructuresManager* m = GraphicsStructures::GraphicsStructuresManager::Get();
            int iVar1 = *(int*)m;
            int* slot = (int*)(iVar1 + 0x10);
            return (Graphics::IBaseObject*)((Slot4Fn)*slot)(m, (void*)&a1, (void*)&a2, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), a3, a4, a5,
                            (const void*)&g_emptyString, (const void*)&g_emptyString, 0);
        }
    }
    GraphicsStructures::GraphicsStructuresManager* m = GraphicsStructures::GraphicsStructuresManager::Get();
    return (Graphics::IBaseObject*)m->slot2((int)&a1, (int)&a2, a3, a4, a5, (const void*)&g_emptyString, (const void*)&g_emptyString);
}
