namespace Multithreading {
class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

class Core {
public:
    template<class T> void VectorRemoveValue(T* value);
};

class UnkPlayer {
public:
    virtual void unk0(int arg);
};

namespace FacialAnimation {
class FacialAnimationManager {
public:
    char pad0[0x50];
    Core vecs50;
    char pad1[0xa8 - 0x50 - 4];
    int mutexA8;
    bool DestroyPlayer(void* player);
};
}

// FUNCTION: 0x0084D060
bool FacialAnimation::FacialAnimationManager::DestroyPlayer(void* player)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    UnkPlayer* p = (UnkPlayer*)player;
    *(void* volatile*)&player = p;
    if (p == 0) {
        return false;
    }
    vecs50.VectorRemoveValue<void*>(&player);
    p->unk0(1);
    return true;
}
