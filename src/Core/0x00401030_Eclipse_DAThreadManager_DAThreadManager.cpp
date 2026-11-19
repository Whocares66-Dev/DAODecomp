// Candidate for 0x00401030 Eclipse::DAThreadManager::~DAThreadManager. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Multithreading {
class ThreadManager {
public:
    virtual ~ThreadManager();
    virtual void* GetNextTask(unsigned int threadIndex);
    virtual void Initialize(bool singleThreaded) = 0;
    virtual bool IsMultithreaded();
};
}

namespace Eclipse {
class DAThreadManager : public Multithreading::ThreadManager {
public:
    virtual ~DAThreadManager();
    virtual void Initialize(bool singleThreaded);
    virtual bool IsMultithreaded();
};
}

// FUNCTION: 0x00401030
Eclipse::DAThreadManager::~DAThreadManager() {
}
