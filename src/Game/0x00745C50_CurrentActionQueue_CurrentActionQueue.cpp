#include "CommandPool.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include <C2DASource.h>

// Isolate the legacy pool and vector declarations in this header from the
// complete CommandPool declaration above. Both describe the same pool layout.
namespace command_handler_header {
#include "CSCommandHandler.h"
}
using command_handler_header::CSCommandHandler;
namespace std {
template<class T>
struct list {
    list(int allocator);
    void _Tidy() throw();
    ~list() throw() { _Tidy(); }
};
}



class AIMaster {
public:
    int pad0[0x6c / 4];
    CSCommandHandler* commandHandler;
};

class CClientExoApp_data {
public:
    int pad0[0x1ac / 4];
    AIMaster* aiMaster;
};

class CClientExoApp {
public:
    CClientExoApp_data CClientExoApp_data;
};

extern CClientExoApp* g_clientExoApp;

class CurrentActionQueue {
public:
    ~CurrentActionQueue();
    void ReleaseSubActions();
    int command;
    unsigned char clearedWhileRunning;
    int running;
    std::list<int> subActions;
};

// FUNCTION: 0x00745C50
CurrentActionQueue::~CurrentActionQueue()
{
    ReleaseSubActions();
    if (command != 0) {
        reinterpret_cast<CommandPool&>(g_clientExoApp->CClientExoApp_data.aiMaster->commandHandler->pool).Release((void*)this);
        command = 0;
    }
}
