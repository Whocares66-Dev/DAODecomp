// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x0073C9E0 CCObject::ForScript_RemoveCommand.

// These legacy headers carry independent dependency declarations. Keep their
// private views separate while adopting the complete public classes.
#define C2DASource RulesC2DASource
#include "CRules.h"
#undef C2DASource
#include "Command.h"
#define Command PoolCommand
#define vector PoolVector
#include "CommandPool.h"
#undef vector
#undef Command
#define CommandPool HandlerCommandPool
#define vector HandlerVector
#include "CSCommandHandler.h"
#undef vector
#undef CommandPool

namespace std {
template<class A, class B> struct pair {
    int pad[3];
    pair();
};
template<class K, class V> struct map {
    void* erase(void* outIterator, void* iterator);
};
}

namespace ECBase {
template<class T> class ECList {
public:
    void* GetNext_0xC(void* iterator);
    void* erase(void* outIterator, void* iterator);
};
}

class Stub {
public:
    int pad[4];
    void* ListFrontOrDefault(void* out);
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

class CurrentActionQueue {
public:
    int firstCommand;
};

class CCObject {
public:
    int pad0[0xb3];
    Stub commandQueue;
    CurrentActionQueue* currentActionQueue; // 0x2DC
    int unk2E0;
    int GetCurrentCommand();
    void ClearCurrentCommand(int p1, int p2, unsigned char p3, unsigned char p4);
    void ForScript_RemoveCommand(short commandId);
};

__declspec(noinline) int CCObject::GetCurrentCommand()
{
    return this->currentActionQueue->firstCommand;
}

// FUNCTION: 0x0073C9E0
void CCObject::ForScript_RemoveCommand(short commandId)
{
    std::pair<int, bool> it;
    Command* cur = (Command*)GetCurrentCommand();
    if (cur != 0 && cur->sequence == (unsigned short)commandId) {
        ClearCurrentCommand(-2, 0, 1, 0);
        return;
    }
    for (Command* cmd = *(Command**)commandQueue.ListFrontOrDefault(&it); cmd != 0;
         cmd = *(Command**)((ECBase::ECList<Command*>*)&commandQueue)->GetNext_0xC(&it)) {
        if (cmd->sequence == (unsigned short)commandId) {
            int outIt[3];
            ((ECBase::ECList<Command*>*)&commandQueue)->erase(&outIt, &it);
            reinterpret_cast<CommandPool*>(&g_clientExoApp->aiMaster->commandHandler->pool)->Release((unsigned int*)&cmd);
            return;
        }
    }
}

