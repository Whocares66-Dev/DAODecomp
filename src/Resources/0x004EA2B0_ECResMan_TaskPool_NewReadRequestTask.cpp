#include <windows.h>

namespace Multithreading { class Task { public: Task(int); }; }

namespace ECResMan {

class ReadRequestTask {
public:
    ReadRequestTask();
};

class TaskPool {
public:
    ReadRequestTask* Acquire();
    ReadRequestTask* NewReadRequestTask();
};

struct Slot {
    ReadRequestTask* volatile p;
};

struct TaskGuard {
    ReadRequestTask* q;
    TaskGuard(ReadRequestTask* x) { *(ReadRequestTask* volatile*)&q = x; }
    ~TaskGuard() { q = 0; }
};

// FUNCTION: 0x004EA2B0
ReadRequestTask* TaskPool::NewReadRequestTask()
{
    ReadRequestTask* r = Acquire();
    Slot s;
    s.p = r;
    if (r != 0) {
        TaskGuard g(r);
        r->ReadRequestTask::ReadRequestTask();
    }
    return r;
}

}
