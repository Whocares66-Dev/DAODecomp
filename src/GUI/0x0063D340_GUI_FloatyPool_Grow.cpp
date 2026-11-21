#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
template <class T>
class vector {
public:
    int pad[4];
    void push_back(const void* value);
    void resize(unsigned int n);
};
}

void* operator_new(unsigned int size);

namespace ECBase {
template <class T>
class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    T* end;
    void resize(unsigned int n);
    __forceinline void AtOffset(unsigned int idx, const volatile unsigned int& off, T*& result) {
        if (idx < size()) {
            result = first;
            _ReadWriteBarrier();
            result = (T*)((char*)result + off);
        } else result = &s_default;
    }
    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
};
}

namespace GUI {

class StatsFloaty {
public:
    int unk0[24];
};

template <class T>
class FloatyPool {
public:
    std::vector<StatsFloaty*> chunks;
    ECBase::ECDynArray<StatsFloaty*> items;
    bool Grow(unsigned int n);
};

// FUNCTION: 0x0063D340
template <class T>
bool FloatyPool<T>::Grow(unsigned int n)
{
    unsigned int count = n;
    if (n <= 1) {
        count = 1;
    }
    T* pv = (T*)operator_new(count * sizeof(T));
    if (pv == 0) {
        return false;
    }
    n = (unsigned int)pv;
    chunks.push_back(&n);
    ECBase::ECDynArray<StatsFloaty*>* tail = &items;
    unsigned int idx = tail->size();
    ((std::vector<unsigned int>*)tail)->resize(idx + count);
    if (count > 0) {
        n = idx * 4;
        do {
            StatsFloaty** slot;
            tail->AtOffset(idx, n, slot);
            _ReadWriteBarrier();
            n += 4;
            *slot = (StatsFloaty*)pv;
            ++idx;
            ++pv;
            --count;
        } while (count != 0);
    }
    return true;
}

template bool FloatyPool<StatsFloaty>::Grow(unsigned int n);

}



