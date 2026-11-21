#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template <class T>
struct vector {
    int pad0;
    T* first;
    T* last;
    T* end;
    unsigned int size();
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template <class T>
struct ECDynArray {
    unsigned int size() const { return unk4 == 0 ? 0 : (unsigned int)((unk8 - unk4) >> 2); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(T*)(unk4 + n * 4);
    }
    void* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
    int pad0;
    int unk4;
    int unk8;
    int unkC;
    static T s_default;
};
}

namespace Multithreading {

}

void __cdecl operator_delete(void* p);

struct CommandPool {
    std::vector<void*> blocks;
    std::vector<void*> records;
    unsigned int usedCount;
    Multithreading::Mutex mutex;
    ~CommandPool();
    void ReleaseAll();
};

// FUNCTION: 0x00745BA0
CommandPool::~CommandPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (((std::vector<unsigned int>*)this)->size() > 0) {
        do {
            ECBase::ECDynArray<void*>* b = (ECBase::ECDynArray<void*>*)&blocks;
            operator_delete(*(void**)b->At(i));
            ++i;
        } while (i < ((std::vector<unsigned int>*)this)->size());
    }
}
