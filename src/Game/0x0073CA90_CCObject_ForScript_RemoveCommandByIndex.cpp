#include "CommandPool.h"  // verified class header (tools/adopt.py)
namespace std {
template<class A, class B> struct pair {
    A first;
    B second;
    pair();
};
template<class K, class V> struct map {
    void* erase(void* outIterator, void* iterator);
};
}



class CSCommandHandler {
public:
    int pad0;
    CommandPool pool;
};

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

class Stub {
public:
    void* ListFrontOrDefault(void* iterator);
};

namespace ECBase {
template<class T> class ECList {
public:
    void* GetNext_0xC(void* iterator);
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
    int local_1c;
    int* puVar1 = (int*)commandQueue.ListFrontOrDefault(&it);
    local_1c = *puVar1;
    unsigned int uVar2 = 0;
    if (local_1c != 0) {
        do {
            if (uVar2 == param_1) {
                int outIt[3];
                ((std::map<int, void*>*)&commandQueue)->erase(outIt, &it);
                g_clientExoApp->aiMaster->commandHandler->pool.Release(&local_1c);
                return;
            }
            puVar1 = (int*)((ECBase::ECList<int>*)&commandQueue)->GetNext_0xC(&it);
            uVar2 = uVar2 + 1;
            local_1c = *puVar1;
        } while (local_1c != 0);
    }
}
