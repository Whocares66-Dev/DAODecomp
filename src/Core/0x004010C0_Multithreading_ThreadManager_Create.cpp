namespace Eclipse {
class DAThreadManager {
public:
    DAThreadManager();
    char pad0[0x6c];
};
}

namespace Multithreading {
class ThreadManager {
public:
    static void Create();
};
}

extern void* g_threadManager;

// FUNCTION: 0x004010C0
void Multithreading::ThreadManager::Create()
{
    Eclipse::DAThreadManager* local = new Eclipse::DAThreadManager();
    g_threadManager = local;
}
