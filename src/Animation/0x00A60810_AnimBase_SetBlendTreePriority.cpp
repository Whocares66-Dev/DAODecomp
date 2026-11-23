#include <windows.h>
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#pragma optimize("", off)
#pragma push_macro("__forceinline")
#define __forceinline __declspec(noinline) inline
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
#pragma pop_macro("__forceinline")

#pragma optimize("", on)

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void RemoveAt(unsigned int index);
    void InsertAt(const T* value, unsigned int index);
};
}

class TreeNameCopy {
    wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
public:
    __forceinline ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(storage); }
    __forceinline TreeNameCopy(const ECBase::ECString& source) {
        value().ECString::ECString(source);
    }
    __forceinline ~TreeNameCopy() { value().~ECString(); }
};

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


#pragma strict_gs_check(on)
// FUNCTION: 0x00A60810
void AnimBase::MoveTreeToPosition(void* treeName, int position)
{
    std::wstring* tree = (std::wstring*)treeName;
    if (tree->_Mysize != 0) {
        TreeNameCopy copy(*(ECBase::ECString*)tree);
        ECBase::ECString& name = copy.value();
        bool hasExt;
        {
            std::wstring extension(L".anb");
            hasExt = name.EndsWith(&extension, 4);
        }
        if (hasExt) {
            name.resize(name._Mysize - 4);
        }
        Multithreading::ScopedLock lock(mutex, true);
        ECBase::ECDynArray<std::wstring>* arr = &treeNames;
        int idx = ((Core*)arr)->VectorIndexOf((std::wstring&)name);
        if (idx != -1) {
            if (position != 0) {
                if (position != 0x7fffffff) {
                    if (idx != position) { arr->RemoveAt(idx); arr->InsertAt(&name, position); }
                } else {
                    if (idx != (int)(((std::vector<ECBase::ECString>*)arr)->size() - 1)) {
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
