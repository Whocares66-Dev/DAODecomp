#include <intrin.h>

namespace OC3Ent { namespace Face {

void* FxAlloc(unsigned bytes);
void FxFree(void* data, unsigned bytes);

struct FxArchive {
    int unk00;
    int mode;
    unsigned GetSDKVersion();
    FxArchive* FUN_00A0E2E0(void* version);
    FxArchive* FUN_00A0E350(unsigned* count);
};

struct FxData {
    int unk00;
    int count;
    struct {
        void* data;
        unsigned capacity;
        unsigned size;
    } buffer;
};

void FUN_00A1AAB0(void* storage);
FxArchive* FUN_00A1A880(FxArchive* archive, FxData* element);
void FUN_00A1AB80(FxData* begin, FxData* end);

template<class T>
__forceinline void FxSwap(T& a, T& b) {
    T old = a;
    a = b;
    b = old;
}

template<class T>
struct FxArray {
    T* data;
    unsigned capacity;
    unsigned size;

    __forceinline FxArray(unsigned n) {
        if (!n)
            data = 0;
        else
            data = static_cast<T*>(FxAlloc(n * sizeof(T)));
        capacity = n;
        size = 0;
    }

    __forceinline ~FxArray() {
        FUN_00A1AB80(data, data + size);
        FxFree(data, capacity * sizeof(T));
    }

    FxArchive* FUN_00A1AE20(FxArchive* archive);
};

// Serializes the array elements and replaces the array's storage when loading.
// FUNCTION: 0x00A1AE20
template<> FxArchive* FxArray<FxData>::FUN_00A1AE20(FxArchive* archive) {
    if (archive->GetSDKVersion() < 1700 && (archive->mode == 0 || archive->mode == 1)) {
        unsigned version = 0;
        archive->FUN_00A0E2E0(&version);
    }
    unsigned count = size;
    archive->FUN_00A0E350(&count);
    bool saving = archive->mode == 4 || archive->mode == 2 || archive->mode == 3;
    if (saving) {
        for (unsigned i = 0; i < count; ++i)
            FUN_00A1A880(archive, data + i);
    } else {
        FxArray tmp(count);
        for (unsigned i = 0; i < count; ++i) {
            FUN_00A1AAB0(tmp.data + i);
            FUN_00A1A880(archive, tmp.data + i);
        }
        tmp.size = count;
        FxSwap(data, tmp.data);
        FxSwap(capacity, tmp.capacity);
        FxSwap(size, tmp.size);
    }
    return archive;
}

} }
