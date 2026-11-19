namespace Multithreading {

class ThreadManager {
public:
    virtual ~ThreadManager();
    virtual void* GetNextTask(unsigned int threadIndex);
    virtual void Initialize(bool singleThreaded) = 0;
    virtual bool IsMultithreaded();
    static void Destroy();
    char pad1[0x10];
};

}

extern Multithreading::ThreadManager* g_threadManager;

// FUNCTION: 0x004BBE10
void __cdecl Multithreading::ThreadManager::Destroy(void)
{
    if (g_threadManager != 0) {
        delete g_threadManager;
        g_threadManager = 0;
    }
}
