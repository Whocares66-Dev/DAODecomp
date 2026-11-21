#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

namespace std {
template<class T>
class vector {
public:
    int proxy;
    T* first;
    T* last;
    T* end;

    void push_back(const T& value);
    void resize(unsigned int count);

    __forceinline unsigned int size() const {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }
};
}

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;

    __forceinline void AtOffset(unsigned int index,
                                const volatile unsigned int& byteOffset,
                                T*& slot) {
        if (index < this->size()) {
            slot = this->first;
            _ReadWriteBarrier();
            slot = reinterpret_cast<T*>(reinterpret_cast<char*>(slot) + byteOffset);
        } else {
            slot = &s_default;
        }
    }
};
}

void* operator_new(unsigned int size);

namespace GUI {
class ActionBarFloaty {
    char pad0[0x60];
};

template<class T>
class FloatyPool {
    std::vector<unsigned int> chunks;
    ECBase::ECDynArray<T*> freeList;
public:
    bool Grow(unsigned int n);
};

// FUNCTION: 0x0063D820
template<class T>
bool FloatyPool<T>::Grow(unsigned int n)
{
    unsigned int count = n > 1 ? n : 1;
    T* next = static_cast<T*>(operator_new(count * sizeof(T)));
    if (!next) {
        return false;
    }

    n = reinterpret_cast<unsigned int>(next);
    chunks.push_back(n);
    ECBase::ECDynArray<T*>* list = &freeList;
    unsigned int index = list->size();
    list->resize(index + count);
    if (count > 0) {
        n = index * sizeof(T*);
        do {
            T** slot;
            list->AtOffset(index, n, slot);
            _ReadWriteBarrier();
            n += sizeof(T*);
            *slot = next;
            ++index;
            ++next;
        } while (--count);
    }
    return true;
}

template bool FloatyPool<ActionBarFloaty>::Grow(unsigned int n);
}

