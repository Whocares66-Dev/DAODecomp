// Candidate for 0x0073C9E0 CCObject::ForScript_RemoveCommand.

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
};
}

class Stub {
public:
    int pad[4];
    void* ListFrontOrDefault(void* out);
};

class CommandPool {
public:
    void Release(unsigned int* p);
};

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

class CurrentActionQueue {
public:
    int firstCommand;
};

struct Command {
    short id;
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
    if (cur != 0 && cur->id == commandId) {
        ClearCurrentCommand(-2, 0, 1, 0);
        return;
    }
    for (Command* cmd = *(Command**)commandQueue.ListFrontOrDefault(&it); cmd != 0;
         cmd = *(Command**)((ECBase::ECList<Command*>*)&commandQueue)->GetNext_0xC(&it)) {
        if (cmd->id == commandId) {
            int outIt[3];
            ((std::map<int, void*>*)&commandQueue)->erase(&outIt, &it);
            g_clientExoApp->aiMaster->commandHandler->pool.Release((unsigned int*)&cmd);
            return;
        }
    }
}
