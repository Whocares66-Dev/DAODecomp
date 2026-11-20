extern unsigned int DAT_00c355f8;
void __cdecl _invalid_parameter_noinfo();

namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int pad0[2];
};
}

struct Core {
    template<class T>
    unsigned int VectorIndexOf(T* value);
    int unk0;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    unsigned int& operator[](unsigned int i) {
        if (i < size()) {
            return vec_at(i);
        }
        return DAT_00c355f8;
    }
    unsigned int& vec_at(unsigned int i) {
        if (!(i < size())) {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
};

class SwapRemoveList {
public:
    void Remove(unsigned int* value);
    int pad0[4];
    Core list;
    unsigned int count;
    int mutex;
};

// FUNCTION: 0x006AEC30
void SwapRemoveList::Remove(unsigned int* value)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = list.VectorIndexOf(value);
    if (idx == (unsigned int)-1)
        return;
    if (idx >= count)
        return;
    --count;
    list[idx] = list[count];
    list[count] = *value;
    *value = 0;
}
