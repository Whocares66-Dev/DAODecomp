// Candidate for 0x0073D000 CCObject::QueueNewCommand.

#include "Command.h"
// CommandPool's header retains its own opaque command and vector declarations.
// Isolate these legacy declarations from the full Command definition above.
#define Command CommandPoolRecord
#define vector CommandPoolVector
#include "CommandPool.h"
#undef vector
#undef Command

class CommandHolder {
public:
    int pad0[0x1b];
    CommandPool* pool;
};

class ClientExoApp {
public:
    int pad0[0x6b];
    CommandHolder* holder;
};

extern ClientExoApp* g_clientExoApp;

class CCObject {
public:
    void AddCommand(Command* cmd, int a, int b);
    int QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7);
};

// FUNCTION: 0x0073D000
int CCObject::QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7)
{
    Command* cmd = reinterpret_cast<Command*>(g_clientExoApp->holder->pool->New());
    cmd->SetType(type);
    cmd->data = reinterpret_cast<CDataArrays*>(a2);
    cmd->isStatic = a4;
    cmd->signalComplete = a7;
    cmd->playerIssued = a5;
    AddCommand(cmd, a3, a6);
    return 1;
}
