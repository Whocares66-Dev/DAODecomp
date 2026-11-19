// Candidate for 0x0084CB60 FacialAnimation::FacialAnimationManager::Update.

namespace Multithreading {
class ScopedLock {
public:
    int unk0;
    int unk4;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

namespace FacialAnimation {
class FacialAnimationManager {
public:
    int pad0[0xa8 / 4];
    int mutexA8;
    bool UpdatePlayers(double dt);
    bool Update(double dt);
};
}

// FUNCTION: 0x0084CB60
bool FacialAnimation::FacialAnimationManager::Update(double dt)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    return UpdatePlayers(dt);
}
