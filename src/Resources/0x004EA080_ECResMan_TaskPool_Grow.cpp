#include <intrin.h>
void* __cdecl operator_new(unsigned int size);

namespace std {
template<class T> struct vector {
    vector(unsigned int n = 0);
    ~vector();
    static T s_default;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    void push_back(const T& value);
    void resize(unsigned int newSize);
    int head;
    T* first;
    T* last;
    T* end;
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive = false, int unused = 0);
    ~Mutex();
    int pad[8];
};
}

namespace ECResMan {
class TaskPool {
public:
    TaskPool(unsigned int initialCount);
    ~TaskPool();
    bool Grow(unsigned int count);
    std::vector<void*> unk00;
    std::vector<unsigned int> unk10;
    unsigned int unk20;
    Multithreading::Mutex mutex24;
};
}

// FUNCTION: 0x004EA080
bool ECResMan::TaskPool::Grow(unsigned int count)
{
    unsigned int n = count;
    if (count <= 1) {
        n = 1;
    }
    unsigned char* block = (unsigned char*)operator_new(n * 0x48);
    if (block == 0) {
        return false;
    }
    reinterpret_cast<void*&>(count) = (void*)block;
    unk00.push_back(reinterpret_cast<void*&>(count));
    std::vector<unsigned int>& list = unk10;
    unsigned int idx = list.size();
    list.resize(idx + n);
    if (n > 0) {
        count = idx * 4;
        do {
            unsigned int* slot;
            if (list.first == 0 || idx >= list.size()) {
                slot = &std::vector<unsigned int>::s_default;
            } else {
                slot = list.first;
                _ReadWriteBarrier();
                (char*&)slot += count;
            }
            _ReadWriteBarrier();
            count += 4;
            *slot = (unsigned int)block;
            ++idx;
            block += 0x48;
            --n;
        } while (n != 0);
    }
    return true;
}
