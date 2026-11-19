// Candidate for 0x00401000 Eclipse::DAThreadManager::DAThreadManager. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Multithreading {
class ThreadManager {
public:
    ThreadManager();
    virtual ~ThreadManager();
    virtual void* GetNextTask(unsigned int threadIndex);
    virtual void Initialize(bool singleThreaded) = 0;
    virtual bool IsMultithreaded();
    char pad0[0x64];
};
}

namespace Eclipse {
class DAThreadManager : public Multithreading::ThreadManager {
public:
    DAThreadManager();
    virtual ~DAThreadManager();
    virtual void Initialize(bool singleThreaded);
    virtual bool IsMultithreaded();
    unsigned char unk68;
};
}

// FUNCTION: 0x00401000
Eclipse::DAThreadManager::DAThreadManager() {
    unk68 = 1;
}
