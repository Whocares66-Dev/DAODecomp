namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow) throw();
    ~ScopedLock() throw();
    int unk0;
    int unk4;
};
}

namespace Core {
class ListQueue {
public:
    void* PopFront() throw();
    int pad0[2];
    int count8;
};
}

namespace Animation {
class AnimationManager {
public:
    void* PopEvent(unsigned char which);
    int pad0[2];
    int count8;
    int pad1[(0xa0 - 0xc) / 4];
    Core::ListQueue queueA0;
    int pad2[(0xe0 - 0xa0 - sizeof(Core::ListQueue)) / 4];
    int mutexE0;
};
}

// FUNCTION: 0x0080E8C0
void* Animation::AnimationManager::PopEvent(unsigned char which)
{
    Multithreading::ScopedLock lock(&mutexE0, true);
    void* result = 0;
    Core::ListQueue* p = (Core::ListQueue*)((char*)this + 0xa0);
    if ((which & 1) == 0) {
        p = (Core::ListQueue*)((char*)this + 0xb0);
    }
    if (p->count8 != 0) {
        result = p->PopFront();
    }
    return result;
}
