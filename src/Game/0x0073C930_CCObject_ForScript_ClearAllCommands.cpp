#include "CommandPool.h"  // verified class header (tools/adopt.py)
#include <utility>
// The queue's cursor (node, owner and a flag): its constructor is a function of its own in the exe (0x005389F0).
template<> std::pair<int[2], bool>::pair();
// Isolate the older embedded pool/vector declarations in this header.
#include "CSCommandHandler.h"  // verified class header (tools/adopt.py)

class CCommand { public: int pad0[3]; int unkC; };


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
class Core {
public:
    template<class T> void ListRemoveValue(T* value);
};
namespace ECBase {
template<class T> class ECList : public Core {
public:
    int unk0, unk4, unk8, unkC;
    unsigned int* ListFrontOrDefault(std::pair<int[2], bool>* it);
    void* GetNext_0xC(std::pair<int[2], bool>* it);
};
}
class CCObject {
public:
    char pad0[0x2cc];
    ECBase::ECList<int> commandQueue;
    void ClearCurrentCommand(int a, int b, unsigned char c, unsigned char d);
    void ForScript_ClearAllCommands(int param_1, int param_2);
};
// FUNCTION: 0x0073C930
void CCObject::ForScript_ClearAllCommands(int param_1, int param_2)
{
    CSCommandHandler* h = g_clientExoApp->aiMaster->commandHandler;
    std::pair<int[2], bool> it;
    unsigned int item = *commandQueue.ListFrontOrDefault(&it);
    while (it.second == 1) {
        CCommand* cur = (CCommand*)item;
        CCommand* next = *(CCommand**)commandQueue.GetNext_0xC(&it);
        if (cur != 0 && cur->unkC == 0) {
            commandQueue.ListRemoveValue(&item);
            reinterpret_cast<CommandPool*>(&h->pool)->Release(&item);
        }
        item = (unsigned int)next;
    }
    ClearCurrentCommand(-2, 0, param_1, param_2);
}
