#include "CommandPool.h"  // verified class header (tools/adopt.py)
// Isolate the older embedded pool/vector declarations in this header.
#define CommandPool CSCommandHandlerPoolLayout
#define vector CSCommandHandlerVector
#include "CSCommandHandler.h"  // verified class header (tools/adopt.py)
#undef vector
#undef CommandPool
namespace std {
template<class T> struct _Tree_iterator { void* owner; void* node; };
template<class A, class B> struct pair {
    pair();
    A first;
    B second;
};
}
typedef std::pair<std::_Tree_iterator<int>, bool> CommandIterator;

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
    unsigned int* ListFrontOrDefault(CommandIterator* it);
    void* GetNext_0xC(CommandIterator* it);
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
    CommandIterator it;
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
