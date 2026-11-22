// The VC8 SDK and CRT disagree on these two intrinsic declarations.
#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>

#define vf04 vfunction2_for_GFxLoaderTask
#define vf08(parameter) FUN_0091F010(char)
#include "GFxLoaderTask.h"
#undef vf08
#undef vf04
namespace LogHeader {
#include "GFxLogBase.h"
}

// The process header embeds an older copy of the task hierarchy. Use the
// consolidated loader base (and its out-of-line destructor) for the process.
#define GRefCountBaseImpl ProcessRefCountBaseImpl
#define GRefCountBase ProcessRefCountBase
#define GFxTask ProcessTask
#pragma push_macro("GFxLoaderTask")
#define GFxLoaderTask ProcessLoaderTask
// Switch back to the consolidated base after the embedded class's last field.
#define padLoader padLoader; __pragma(pop_macro("GFxLoaderTask"))

#include "GFxLoadProcess.h"
#undef padLoader
#undef GFxTask
#undef GRefCountBase
#undef GRefCountBaseImpl

#define GFxLogBase StreamLogBase
#define GFxLogConstants StreamLogConstants
#include "GFxStream.h"
#undef GFxLogConstants
#undef GFxLogBase
class GMemory {
public:
    static void __stdcall Free(void*);
};

template<class T> struct GArrayDataBase {
    T* data;
    unsigned size, capacity;
    void Clear();
    ~GArrayDataBase() throw() { Clear(); }
};

struct ArrayPair {
    int raw[6];

    __forceinline void Clear() throw() {
        int count = 2;
        int* entry = raw + count * 3;
        for (int i = count - 1; i >= 0; --i) {
            unsigned capacity = entry[-1];
            entry -= 3;
            unsigned flags = capacity >> 30;
            entry[1] = 0;
            if (!(flags ? (((unsigned char)(flags >> 1) & 1) && (capacity & 0x3fffffff) > 0 || (flags & 1)) : false)) {
                entry[2] = capacity & 0xc0000000;
                if (entry[0])
                    GMemory::Free(reinterpret_cast<void*>(entry[0]));
                entry[0] = 0;
            } else if (entry[0]) {
                GMemory::Free(reinterpret_cast<void*>(entry[0]));
            }
        }
    }
};

struct RefPtr {
    LONG* p;

    ~RefPtr() throw() {
        LONG* ref = p;
        if (InterlockedExchangeAdd(ref + 2, -1) - 1 == 0)
            GMemory::Free(ref);
    }
};

struct StreamData {
    GFxStream stream;
    char pad70[0x23c];
    RefPtr unk2ac, unk2b0;
    __forceinline ~StreamData() throw() {}
};

static __forceinline void ReleaseOwner(Ref* owner) {
    if (owner)
        owner->vt->release(owner, 0);
}

// Releases the load process and its owned resources.
// FUNCTION: 0x0091F050
GFxLoadProcess::~GFxLoadProcess() throw() {
    GRefCountBaseImpl* resource = reinterpret_cast<GRefCountBaseImpl*>(unk2B4);
    if (resource)
        delete resource;

    reinterpret_cast<GArrayDataBase<int>*>(const_cast<unsigned*>(&unk304))->~GArrayDataBase<int>();
    reinterpret_cast<ArrayPair*>(const_cast<unsigned*>(&unk2EC))->Clear();
    reinterpret_cast<StreamData*>(&stream)->~StreamData();
    ReleaseOwner(unk28);
    ReleaseOwner(reinterpret_cast<Ref*>(unk24));
}
