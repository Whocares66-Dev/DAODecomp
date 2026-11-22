#include <intrin.h>
namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned size);

struct FxArchive {
    int unk0;
    int mode;
    unsigned GetArchiveVersion();
    FxArchive* FUN_00A0E2E0(void*);
    FxArchive* FUN_00A0E350(unsigned*);

    __forceinline bool IsSaving() const {
        if (mode == 4) return true;
        if (mode == 2) return true;
        if (mode == 3) return true;
        return false;
    }
};

class FxAnim {
public:
    virtual void vf00();
    virtual void vf04();
    virtual ~FxAnim();
    virtual void Serialize(FxArchive*);
    char pad4[0x50];

    __forceinline void SerializeAt(unsigned i, FxArchive* ar) {
        FxAnim& anim = this[i];
        anim.Serialize(ar);
    }
};

template<class T> struct FxArray;
} }

void __cdecl FUN_00A0D7C0(OC3Ent::Face::FxAnim*);
void __fastcall FUN_00A0C980(OC3Ent::Face::FxArray<OC3Ent::Face::FxAnim>*);

namespace OC3Ent { namespace Face {

template<class T>
struct FxArray {
    T* data;
    unsigned capacity;
    unsigned size;

    __forceinline FxArray(unsigned n, unsigned& saved, unsigned emptyCapacity) {
        const unsigned reserved = n ? n : emptyCapacity;
        saved = reserved;
        if (n == 0)
            static_cast<T* volatile&>(data) = 0;
        else
            static_cast<T* volatile&>(data) = static_cast<T*>(FxAlloc(n * sizeof(T)));
        capacity = reserved;
        size = 0;
    }

    ~FxArray() { FUN_00A0C980(this); }
    FxArchive* FUN_00A0D9B0(FxArchive* ar);
};

// Serializes an animation group's array and replaces its storage when loading.
// FUNCTION: 0x00A0D9B0
template<> FxArchive* FxArray<FxAnim>::FUN_00A0D9B0(FxArchive* ar) {
    unsigned cap;
    unsigned version = ar->GetArchiveVersion();
    if (version < 0x6a4 && (ar->mode == 0 || ar->mode == 1)) {
        cap = 0;
        ar->FUN_00A0E2E0(&cap);
    }
    unsigned count = size;
    ar->FUN_00A0E350(&count);
    if (ar->IsSaving()) {
        for (unsigned i = 0; i < count; ++i)
            data->SerializeAt(i, ar);
    } else {
        FxArray a(count, cap, 0);
        unsigned allocated = a.capacity;
        if (count > 0) {
            FxAnim* cur = a.data;
            unsigned i = 0;
            do {
                FUN_00A0D7C0(cur);
                cur->Serialize(ar);
                ++i;
                ++cur;
            } while (i < count);
            allocated = cap;
        }

        FxAnim*& left = data;
        FxAnim*& right = a.data;
        FxAnim* p = left;
        _WriteBarrier();
        left = right;
        _WriteBarrier();
        right = p;

        unsigned& leftCapacity = capacity;
        unsigned& rightCapacity = a.capacity;
        unsigned c = leftCapacity;
        leftCapacity = allocated;
        rightCapacity = c;

        unsigned s = size;
        size = count;
        a.size = s;
    }
    return ar;
}

} }
