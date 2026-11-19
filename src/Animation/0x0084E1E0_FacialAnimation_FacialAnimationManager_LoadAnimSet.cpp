// Candidate for 0x0084E1E0 FacialAnimation::FacialAnimationManager::LoadAnimSet.

namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    void* mutex;
    int state;
};
}

namespace FacialAnimation {
class FacialAnimationManager {
public:
    int pad0[0xa8 / 4];
    int mutexA8;
    bool LoadAnimSetInternal(int arg);
    bool LoadAnimSet(int arg);
};
}

// FUNCTION: 0x0084E1E0
bool FacialAnimation::FacialAnimationManager::LoadAnimSet(int arg)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    return LoadAnimSetInternal(arg);
}
