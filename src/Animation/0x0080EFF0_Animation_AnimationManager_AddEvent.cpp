namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    int unk0;
    int unk4;
};
}

namespace std {
template<class T> class list {
public:
    void push_back(const void* value);
    int pad[4];
};
}

namespace Animation {
class AnimationManager {
public:
    void AddEvent(void* event, unsigned char targets);
    int pad0[2];
    int count8;
    int pad1[(0xa0 - 0xc) / 4];
    std::list<void*> listA0;
    std::list<void*> listB0;
    int pad2[(0xe0 - 0xc0) / 4];
    int mutexE0;
};
}

// FUNCTION: 0x0080EFF0
void Animation::AnimationManager::AddEvent(void* event, unsigned char targets)
{
    if (event != 0) {
        Multithreading::ScopedLock lock(&mutexE0, true);
        if ((targets & 1) != 0) {
            listA0.push_back(&event);
        }
        if ((targets & 2) != 0) {
            listB0.push_back(&event);
        }
    }
}
