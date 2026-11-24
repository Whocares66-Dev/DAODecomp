// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
#include "CommandPool.h"  // verified class header (tools/adopt.py)
#include <utility>
// The queue's cursor (node, owner and a flag): its constructor is a function of its own in the exe (0x005389F0).
template<> std::pair<int[2], bool>::pair();
#include <windows.h>
#include <C2DASource.h>
// The two verified headers carry incompatible CommandPool/vector declarations.
// Keep the handler's complete layout isolated, and use the pool API below.
#include "CSCommandHandler.h"  // verified class header (tools/adopt.py)



class AIMaster {
public:
    char pad0[0x6c];
    CSCommandHandler* commandHandler;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

#include "Stub.h"

namespace ECBase {
template<class T> class ECList {
public:
    void* GetNext_0xC(void* iterator);
    void* erase(void* outIterator, void* iterator);
};
}

class CCObject {
public:
    char pad0[0x2cc];
    Stub commandQueue;
    void ForScript_RemoveCommandByIndex(unsigned short param_1);
};

// FUNCTION: 0x0073CA90
void CCObject::ForScript_RemoveCommandByIndex(unsigned short param_1)
{
    std::pair<int[2], bool> it;
    unsigned int local_1c;
    int* puVar1 = (int*)commandQueue.ListFrontOrDefault(&it);
    local_1c = *puVar1;
    unsigned int uVar2 = 0;
    if (local_1c != 0) {
        do {
            if (uVar2 == param_1) {
                int outIt[3];
                ((ECBase::ECList<int>*)&commandQueue)->erase(outIt, &it);
                reinterpret_cast<CommandPool*>(&g_clientExoApp->aiMaster->commandHandler->pool)->Release(&local_1c);
                return;
            }
            puVar1 = (int*)((ECBase::ECList<int>*)&commandQueue)->GetNext_0xC(&it);
            uVar2 = uVar2 + 1;
            local_1c = *puVar1;
        } while (local_1c != 0);
    }
}

