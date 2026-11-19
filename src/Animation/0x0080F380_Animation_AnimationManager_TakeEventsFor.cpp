#include <windows.h>

namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow) throw();
    ~ScopedLock();
    int unk0;
    int unk4;
};
}

namespace std {
template<class A, class B> struct pair {
    pair();
    A first;
    B second;
};
template<class K, class V> struct map {
    void* erase(void* outIterator, void* iterator);
};
template<class T> struct vector {
    void push_back(void* value);
};
}

class Stub {
public:
    void* ListFrontOrDefault(void* out);
};

namespace ECBase {
class ECList {
public:
    void* GetNext_0xC(void* iterator);
};
}

struct Iter {
    void* a;
    void* b;
};

struct OutTmp {
    Iter it;
    int pad;
};

namespace Animation {
class AnimationManager {
public:
    void TakeEventsFor(int owner, void* out, void* which);
    int pad0[0xa0 / 4];
    int listA0[4];
    int listB0[4];
    int pad1[(0xe0 - 0xc0) / 4 + 0];
    int mutexE0;
};
}

// FUNCTION: 0x0080F380
void Animation::AnimationManager::TakeEventsFor(int owner, void* out, void* which)
{
    Multithreading::ScopedLock lock(&mutexE0, true);
    std::pair<Iter, bool> found;
    std::pair<Iter, bool> key;
    OutTmp tmp;
    void* list = ((unsigned)which & 1) ? (void*)listA0 : (void*)listB0;
    which = *(void**)((Stub*)list)->ListFrontOrDefault(&found);
    while (found.second == true) {
        if (which != 0 && *(int*)((char*)which + 0x14) == owner) {
            key.second = found.second;
            key.first = found.first;
            void* next = *(void**)((ECBase::ECList*)list)->GetNext_0xC(&found);
            ((std::vector<void*>*)out)->push_back(&which);
            ((std::map<int, void*>*)list)->erase(&tmp, &key);
            which = next;
        } else {
            which = *(void**)((ECBase::ECList*)list)->GetNext_0xC(&found);
        }
    }
}
