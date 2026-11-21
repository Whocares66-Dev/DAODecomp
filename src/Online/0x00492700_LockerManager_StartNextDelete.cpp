#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {


class ScopedLock {
public:
    char unk0;
    Mutex* mutex;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
}

void __cdecl _invalid_parameter_noinfo() throw();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unk0c;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    bool empty() const { return size() == 0; }
    T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& Front() {
        unsigned int n;
        if (first != 0 && (n = last - first) != 0) {
            if (!(0 < n)) _invalid_parameter_noinfo();
            return first[0];
        }
        return *(T*)&ECBase::ECDynArray<int>::s_default;
    }
    void RemoveAt(unsigned int index) throw();
};
}

class LockerManager {
public:
    int unk0;
    char pad4[0x2984 - 4];
    int mutex2984[8];
    ECBase::ECDynArray<unsigned int> list29a4;
    bool unk29b4;

    void DeleteFileById(int id);
    bool StartNextDelete();
};

// FUNCTION: 0x00492700
bool LockerManager::StartNextDelete()
{
    int id;
    {
        Multithreading::ScopedLock lock(&mutex2984, true);
        if (list29a4.empty()) {
            unk0 = 0;
            return false;
        }
        id = *(int*)&list29a4.Front();
        list29a4.RemoveAt(0);
    }
    if (id != 0 && unk29b4) {
        unk0 = 5;
        DeleteFileById(id);
        return true;
    }
    return false;
}
