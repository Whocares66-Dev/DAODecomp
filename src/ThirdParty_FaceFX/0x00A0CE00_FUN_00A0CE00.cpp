#include <intrin.h>

namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned bytes);

class FxArchive {
public:
    int unk00;
    int mode;
    unsigned GetSDKVersion();
    FxArchive* FUN_00A0E2E0(void*);
    FxArchive* FUN_00A0E350(unsigned*);
    FxArchive* FUN_00A0E3C0(float*);
    unsigned short FUN_00A0F520(const char*, unsigned, unsigned short);
};

struct FxName {
    int unk00;
    ~FxName();
};

struct FxAnimBoneWeight {
    FxName name;
    float weight;
};

FxArchive* __cdecl FUN_00A09630(FxArchive*, FxName*);
void __cdecl FUN_00A0C8B0(FxName*);

template<class T> struct FxArray;
void __fastcall FUN_00A0CCF0(FxArray<FxAnimBoneWeight>*);

template<class T>
__forceinline void FxSwap(T& left, T& right) {
    T old = left;
    left = right;
    right = old;
}

__forceinline void FxSwap(FxAnimBoneWeight*& left, FxAnimBoneWeight*& right) {
    FxAnimBoneWeight* old = left;
    _WriteBarrier();
    left = right;
    _WriteBarrier();
    right = old;
}

__forceinline void SerializeWeight(FxArchive* archive, FxAnimBoneWeight& bone) {
    archive->FUN_00A0F520("FxAnimBoneWeight", 1, 0);
    FUN_00A09630(archive, &bone.name)->FUN_00A0E3C0(&bone.weight);
}

template<class T> struct FxArray {
    T* data;
    unsigned capacity;
    unsigned count;

    __forceinline FxArray(unsigned n) {
        if (n == 0)
            data = 0;
        else
            data = static_cast<T*>(FxAlloc(n * sizeof(T)));
        capacity = n;
        count = 0;
    }

    ~FxArray() { FUN_00A0CCF0(this); }

    FxArchive* FUN_00A0CE00(FxArchive* archive);
};

void __cdecl FxFree(void*, unsigned);
void __fastcall FUN_00A0CCF0(FxArray<FxAnimBoneWeight>* array) {
    FxAnimBoneWeight* first = array->data;
    FxAnimBoneWeight* end = first + array->count;
    for (; first != end; ++first) {
        if (first)
            first->name.~FxName();
    }
    FxFree(array->data, array->capacity * sizeof(FxAnimBoneWeight));
    array->data = 0;
    array->count = 0;
    array->capacity = 0;
}

// Serializes bone weights and replaces the array when loading from the archive.
// FUNCTION: 0x00A0CE00
template<> FxArchive* FxArray<FxAnimBoneWeight>::FUN_00A0CE00(FxArchive* archive) {
    if (archive->GetSDKVersion() < 1700 && (archive->mode == 0 || archive->mode == 1)) {
        unsigned version = 0;
        archive->FUN_00A0E2E0(&version);
    }
    unsigned size = count;
    archive->FUN_00A0E350(&size);
    bool writing = archive->mode == 4 || archive->mode == 2 || archive->mode == 3;
    if (writing) {
        for (unsigned i = 0; i < size; ++i)
            SerializeWeight(archive, data[i]);
    }
    if (!writing) {
        FxArray tmp(size);
        for (unsigned i = 0; i < size; ++i) {
            FxAnimBoneWeight* current = &tmp.data[i];
            FUN_00A0C8B0(&current->name);
            SerializeWeight(archive, *current);
        }
        FxSwap(data, tmp.data);
        FxSwap(capacity, tmp.capacity);
        unsigned oldCount = count;
        count = size;
        tmp.count = oldCount;
    }
    return archive;
}

} }
