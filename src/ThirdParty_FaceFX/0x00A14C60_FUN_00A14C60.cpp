#include <intrin.h>

namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned bytes);

class FxArchive {
public:
    int unk0;
    int mode;
    unsigned GetSDKVersion();
    FxArchive* FUN_00A0E2E0(void* value);
    FxArchive* FUN_00A0E350(unsigned* value);
};

class FxBone {
public:
    virtual void vf00();
    virtual void vf04();
    virtual ~FxBone();
    virtual void Serialize(FxArchive* archive);
    unsigned unk4[11];
};

void __cdecl FUN_00A14BB0(FxBone* bone);

void __cdecl FxFree(void*, unsigned);

template<class T> struct FxArray {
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

    void FUN_00A14C00();
    ~FxArray() { FUN_00A14C00(); }
    FxArchive* FUN_00A14C60(FxArchive* archive);
};

template<> void FxArray<FxBone>::FUN_00A14C00() {
    FxBone* end = data + size;
    for (FxBone* p = data; p != end; ++p)
        if (p) p->~FxBone();
    FxFree(data, capacity * sizeof(FxBone));
    data = 0;
    size = 0;
    capacity = 0;
}

template<class T>
__forceinline void FxSwap(T& left, T& right) {
    T saved = left;
    left = right;
    right = saved;
}

__forceinline void FxSwap(FxBone*& left, FxBone*& right) {
    FxBone* saved = left;
    _WriteBarrier();
    left = right;
    _WriteBarrier();
    right = saved;
}

__forceinline void Save(FxBone* bone, FxArchive* archive) {
    bone->Serialize(archive);
}

// Serializes the bone array, replacing its contents when loading.
// FUNCTION: 0x00A14C60
template<> FxArchive* FxArray<FxBone>::FUN_00A14C60(FxArchive* archive) {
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
            FxBone* p = tmp.data;
            unsigned i = 0;
            do {
                FUN_00A14BB0(p);
                p->Serialize(archive);
                ++i;
                ++p;
            } while (i < count);
        }
        FxSwap(data, tmp.data);
        FxSwap(capacity, tmp.capacity);
        unsigned oldSize = size;
        size = count;
        tmp.size = oldSize;
    }
    return archive;
}

} }

