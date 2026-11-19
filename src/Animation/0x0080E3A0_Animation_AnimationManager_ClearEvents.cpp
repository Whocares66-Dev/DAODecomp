namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow) throw();
    ~ScopedLock() throw();
    int unk0;
    int unk4;
};
}

namespace Animation {
class AnimationManager {
public:
    void DeleteEventList() throw();
    int pad0[2];
    int count8;
    int pad1[(0xe0 - 0xc) / 4];
    int mutexE0;
    void ClearEvents(unsigned char which);
};
}

// FUNCTION: 0x0080E3A0
void Animation::AnimationManager::ClearEvents(unsigned char which)
{
    Multithreading::ScopedLock lock(&mutexE0, true);
    AnimationManager* p = (AnimationManager*)((char*)this + 0xa0);
    if ((which & 1) == 0) {
        p = (AnimationManager*)((char*)this + 0xb0);
    }
    if (p->count8 != 0) {
        p->DeleteEventList();
    }
}
