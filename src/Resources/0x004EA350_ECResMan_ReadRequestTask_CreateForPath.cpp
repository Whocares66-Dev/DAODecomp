// Candidate for 0x004EA350 ECResMan::ReadRequestTask::CreateForPath.

namespace ECResMan {
class ReadRequestTask;
class TaskPool {
public:
    ReadRequestTask* NewReadRequestTask();
};
class ReadRequestTask {
public:
    void InitWithPath(void* path, int a1, int a2, int a3, unsigned int a4, unsigned int a5);
    static TaskPool s_taskPool;
    static void* __cdecl CreateForPath(void* path, int a, int b, int c);
};
}

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId(void);
}

namespace Stub {
int __cdecl ReturnMaxInt();
}

// FUNCTION: 0x004EA350
void* __cdecl ECResMan::ReadRequestTask::CreateForPath(void* path, int a, int b, int c)
{
    ReadRequestTask* task = s_taskPool.NewReadRequestTask();
    if (task != 0) {
        task->InitWithPath(path, a, b, c, ECMemory::GetCurrentPoolId(), Stub::ReturnMaxInt());
    }
    return task;
}
