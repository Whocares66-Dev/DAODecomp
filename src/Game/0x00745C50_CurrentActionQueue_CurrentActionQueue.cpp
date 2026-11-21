#include "CommandPool.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T>
struct list {
    list(int allocator);
    void _Tidy() throw();
    ~list() throw() { _Tidy(); }
};
}



class CSCommandHandler {
public:
    int pad0[1];
    CommandPool pool;
};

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
        g_clientExoApp->CClientExoApp_data.aiMaster->commandHandler->pool.Release((void*)this);
        command = 0;
    }
}
