#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace ECBase {
template <class T>
class ECDynArray {
public:
    static T s_default;
    T* first;
    T* last;
    T* end;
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

class OffscreenIndicatorFloaty;

namespace std {
template <class T>
class vector {
public:
    int pad0;
    ECBase::ECDynArray<OffscreenIndicatorFloaty*> items;
    void push_back(const T& value);
    void resize(unsigned int n);
};
}

void* __cdecl operator_new(unsigned int size);

namespace GUI {

template <class T>
class FloatyPool {
public:
    char pad0[0x10];
    std::vector<unsigned int> freeList;
    bool Grow(unsigned int n);
};

// FUNCTION: 0x0063D9C0
template <class T>
bool FloatyPool<T>::Grow(unsigned int n)
{
    unsigned int cnt = n;
    if (cnt <= 1) {
        cnt = 1;
    }
    void* p = operator_new(cnt * 0x60);
    if (p == 0) {
        return false;
    }
    n = (unsigned int)p;
    ((std::vector<unsigned int>*)this)->push_back(n);
    std::vector<unsigned int>* fl = &freeList;
    unsigned int idx = fl->items.size();
    fl->resize(idx + cnt);
    if (cnt > 0) {
        n = idx * 4;
        do {
            OffscreenIndicatorFloaty** slot;
            fl->items.AtOffset(idx, n, slot);
            _ReadWriteBarrier();
            n = n + 4;
            *slot = (OffscreenIndicatorFloaty*)p;
            idx = idx + 1;
            p = (char*)p + 0x60;
            cnt = cnt - 1;
        } while (cnt != 0);
    }
    return true;
}

template bool FloatyPool<OffscreenIndicatorFloaty>::Grow(unsigned int n);

}
