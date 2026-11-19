namespace Multithreading {
class ThreadManager {
public:
    int Get();
};
}
extern int g_threadManager;
// FUNCTION: 0x004BBE00
int Multithreading::ThreadManager::Get()
{
    return g_threadManager;
}
