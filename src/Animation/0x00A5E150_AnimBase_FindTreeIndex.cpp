#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad0;
    wchar_t buf[8];
    unsigned int mysize;
    int myres;
    wstring(const wstring& other);
    wstring(const wchar_t* s);
    ~wstring();
    unsigned int size() const { return mysize; }
    bool FUN_004C0F10(const wstring& suffix, int n);
    void FUN_004C3F90(unsigned int n);
};

template<class T> class vector {
public:
    T* first;
    T* last;
    T* end;
    int padv;
    int VectorIndexOf(const T& item);
};
}

namespace Multithreading {

class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    int a;
    int b;
};
}

class AnimBase {
public:
    char pad0[0x64];
    std::vector<std::wstring> treeNames;
    char pad1[0xF4 - 0x64 - 0x10];
    Multithreading::Mutex mutex;

    __forceinline int Lookup(const std::wstring& s)
    {
        Multithreading::ScopedLock lock(&mutex, true);
        return treeNames.VectorIndexOf(s);
    }
    int FindTreeIndex(const std::wstring& name);
};

// FUNCTION: 0x00A5E150
int AnimBase::FindTreeIndex(const std::wstring& name)
{
    std::wstring s(name);
    bool found = s.FUN_004C0F10(L".anb", 4);
    if (found) {
        s.FUN_004C3F90(s.size() - 4);
    }
    return Lookup(s);
}
