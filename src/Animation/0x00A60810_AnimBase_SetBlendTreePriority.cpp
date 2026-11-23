#include <windows.h>
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#pragma optimize("", off)
#pragma push_macro("__forceinline")
#define __forceinline __declspec(noinline) inline
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
#pragma pop_macro("__forceinline")

#pragma optimize("", on)

// Keep the original out-of-line pool-string copy and cleanup calls.
// These string operations are out-of-line calls in the original.
template __declspec(noinline) std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string(const ECBase::PoolString&);
template __declspec(noinline) std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::~basic_string();
template __declspec(noinline) void ECBase::PoolString::resize(ECBase::PoolString::size_type);

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void RemoveAt(unsigned int index);
    void InsertAt(const T* value, unsigned int index);
};
}

// Keep the original GS-protected copy storage and construct its actual pool base string.
class TreeNameCopy {
    typedef ECBase::PoolString PoolString;
    wchar_t storage[sizeof(ECBase::PoolString) / sizeof(wchar_t)];
public:
    __forceinline ECBase::PoolString& value() { return *reinterpret_cast<ECBase::PoolString*>(storage); }
    __forceinline TreeNameCopy(const ECBase::ECString& source) {
        value().PoolString::basic_string(static_cast<const ECBase::PoolString&>(source));
    }
    // This suffix comparison is distinct from ECString::EndsWith (0x004C0EC0).
    bool FUN_004C0F10(const ECBase::ECString& suffix, unsigned count);
    __forceinline ~TreeNameCopy() { value().PoolString::~basic_string(); }
};

// Integer storage keeps the suffix out of the GS buffer group, preserving local/EH offsets.
class TreeNameSuffix {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
public:
    __forceinline ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(storage); }
    __forceinline TreeNameSuffix(const wchar_t* source) { value().ECString::ECString(source); }
    __forceinline ~TreeNameSuffix() { value().~ECString(); }
};

class Core {
public:
    template<class T> int VectorIndexOf(const T& v);
};

class AnimBase {
public:
    char pad0[0x64];
    ECBase::ECDynArray<ECBase::PoolString> treeNames;
    char pad1[0xF4 - 0x74];
    int mutex[8];

    void MoveTreeToPosition(void* treeName, int position);
};


#pragma strict_gs_check(on)
// FUNCTION: 0x00A60810
void AnimBase::MoveTreeToPosition(void* treeName, int position)
{
    ECBase::ECString* tree = (ECBase::ECString*)treeName;
    if (!tree->empty()) {
        TreeNameCopy copy(*tree);
        ECBase::PoolString& name = copy.value();
        bool hasExt;
        {
            TreeNameSuffix extension(L".anb");
            hasExt = copy.FUN_004C0F10(extension.value(), 4);
        }
        if (hasExt) {
            name.resize(name.size() - 4);
        }
        Multithreading::ScopedLock lock(mutex, true);
        ECBase::ECDynArray<ECBase::PoolString>* arr = &treeNames;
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
