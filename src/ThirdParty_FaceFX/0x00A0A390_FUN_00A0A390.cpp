#include <intrin.h>

namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned bytes);

class FxArchive {
public:
    unsigned GetSDKVersion();
    FxArchive* FUN_00A0E2E0(unsigned* value);
    FxArchive* FUN_00A0E350(unsigned* value);
    int unk00;
    int mode;
};

class FxAnimGroup {
public:
    virtual void vf00();
    virtual void vf04();
    virtual ~FxAnimGroup();
    virtual void Serialize(FxArchive* archive);
    unsigned unk04[4];
};

void __cdecl FUN_00A0A0C0(void* storage);

template<class T> class FxArray;
void __fastcall FUN_00A0A240(FxArray<FxAnimGroup>*);

template<class T> class FxArray {
public:
    T* data;
    unsigned capacity;
    unsigned size;

    __forceinline FxArray(unsigned n) {
        if (n == 0)
            data = 0;
        else
            data = static_cast<T*>(FxAlloc(n * sizeof(T)));
        capacity = n;
        size = 0;
    }

    ~FxArray() { FUN_00A0A240(this); }
    FxArchive* FUN_00A0A390(FxArchive* archive);
};

void __cdecl FxFree(void*, unsigned);

void __fastcall FUN_00A0A240(FxArray<FxAnimGroup>* array) {
    FxAnimGroup* p = array->data;
    FxAnimGroup* end = p + array->size;
    for (; p != end; ++p) {
        if (p)
            p->~FxAnimGroup();
    }
    FxFree(array->data, array->capacity * sizeof(FxAnimGroup));
    array->data = 0;
    array->size = 0;
    array->capacity = 0;
}

template<class T>
__forceinline void FxSwap(T& left, T& right) {
    T old = left;
    left = right;
    right = old;
}

__forceinline void FxSwap(FxAnimGroup*& left, FxAnimGroup*& right) {
    FxAnimGroup* old = left;
    _WriteBarrier();
    left = right;
    _WriteBarrier();
    right = old;
}

__forceinline void Save(FxAnimGroup* group, FxArchive* archive) {
    group->Serialize(archive);
}

// Serializes the animation groups, replacing the array when loading.
// FUNCTION: 0x00A0A390
template<> FxArchive* FxArray<FxAnimGroup>::FUN_00A0A390(FxArchive* archive) {
    if (archive->GetSDKVersion() < 1700 && (archive->mode == 0 || archive->mode == 1)) {
        unsigned version = 0;
        archive->FUN_00A0E2E0(&version);
    }
    unsigned count = size;
    archive->FUN_00A0E350(&count);
    bool saving = archive->mode == 4 || archive->mode == 2 || archive->mode == 3;
    if (saving) {
        for (unsigned i = 0; i < count; ++i)
            Save(data + i, archive);
    }
    if (!saving) {
        FxArray tmp(count);
        if (count > 0) {
            FxAnimGroup* p = tmp.data;
            unsigned i = 0;
            do {
                FUN_00A0A0C0(p);
                p->Serialize(archive);
                ++i;
                ++p;
            } while (i < count);
        }
        FxSwap(data, tmp.data);
        FxSwap(capacity, tmp.capacity);
        unsigned n = size;
        size = count;
        tmp.size = n;
    }
    return archive;
}

} }
