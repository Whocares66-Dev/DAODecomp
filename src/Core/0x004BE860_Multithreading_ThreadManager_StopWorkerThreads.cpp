// Candidate for 0x004BE860 Multithreading::ThreadManager::StopWorkerThreads.

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void DeleteAllVirtual(unsigned char freeStorage);
    int pad0[24];
};
}

typedef void* unk_ptr;

namespace Multithreading {

class ThreadManager {
public:
    bool StopWorkerThreads();
    bool DrainWorkerQueues();
    bool ClearAllQueues();
    char pad0[4];
    ECBase::ECDynArray<unk_ptr> ThreadManager_data;
    bool unk64;
};

}

// FUNCTION: 0x004BE860
bool Multithreading::ThreadManager::StopWorkerThreads() {
    bool result = true;
    unk64 = true;
    if (!DrainWorkerQueues() || !ClearAllQueues()) {
        result = false;
    }
    ThreadManager_data.DeleteAllVirtual(0);
    return result;
}
