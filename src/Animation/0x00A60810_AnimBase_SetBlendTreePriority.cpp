#include <windows.h>

namespace std {
class wstring {
public:
    int unk0;
    wchar_t buf[8];
    int length;
    int capacity;
    wstring(const wchar_t* s);
    wstring(const wstring& s);
    ~wstring();
    bool FUN_004C0F10(const wstring& s, int n);
    void resize(int n);
};

template<class T> class vector {
public:
    int pad0[4];
    unsigned int size();
    void push_back(const T& v);
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    __forceinline ECString(const wchar_t* s) : std::wstring(s) {}
};
template<class T> class ECDynArray : public std::vector<T> {
public:
    void RemoveAt(unsigned int index);
    void InsertAt(const T* value, unsigned int index);
};
}

namespace Multithreading {
class ScopedLock {
public:
    int unk0;
    int unk4;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
}

class Core {
public:
    template<class T> int VectorIndexOf(const T& v);
};

class AnimBase {
public:
    char pad0[0x64];
    ECBase::ECDynArray<std::wstring> treeNames;
    char pad1[0xF4 - 0x74];
    int mutex[8];

    void MoveTreeToPosition(void* treeName, int position);
};

// FUNCTION: 0x00A60810
void AnimBase::MoveTreeToPosition(void* treeName, int position)
{
    std::wstring* tree = (std::wstring*)treeName;
    if (tree->length != 0) {
        std::wstring name = *tree;
        bool hasExt = name.FUN_004C0F10(ECBase::ECString(L".anb"), 4);
        if (hasExt) {
            name.resize(name.length - 4);
        }
        Multithreading::ScopedLock lock(mutex, true);
        ECBase::ECDynArray<std::wstring>* arr = &treeNames;
        int idx = ((Core*)arr)->VectorIndexOf(name);
        if (idx != -1) {
            if (position != 0) {
                if (position != 0x7fffffff) {
                    if (idx != position) { arr->RemoveAt(idx); arr->InsertAt(&name, position); }
                } else {
                    if (idx != (int)(arr->size() - 1)) {
                        arr->RemoveAt(idx);
                        arr->push_back(name);
                    }
                }
            } else if (idx != 0) {
                arr->RemoveAt(idx);
                arr->InsertAt(&name, 0);
            }
        }
    }
}
