#include <intrin.h>

namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned bytes);
void __cdecl FxFree(void* memory, unsigned bytes);

struct FxArchive {
    void* stream;
    int mode;
    unsigned GetSDKVersion();
    FxArchive* FUN_00A0E2E0(unsigned short* version);
    FxArchive* FUN_00A0E350(unsigned* value);
    FxArchive* FUN_00A0E3C0(float* value);

    __forceinline bool IsSaving() const {
        if (mode == 4 || mode == 2 || mode == 3)
            return true;
        return false;
    }
};

struct FxName {
    int** name;
    ~FxName();
};

struct PhonemeMapEntry {
    unsigned phoneme;
    FxName name;
    float weight;
};

FxArchive* __cdecl FUN_00A09630(FxArchive* archive, FxName* name);
void __cdecl FUN_00A17300(PhonemeMapEntry* entry);

__forceinline void SerializeEntry(FxArchive* archive, PhonemeMapEntry& entry) {
    unsigned phoneme = entry.phoneme;
    FUN_00A09630(archive->FUN_00A0E350(&phoneme), &entry.name)->FUN_00A0E3C0(&entry.weight);
    entry.phoneme = phoneme;
}

template<class T>
struct FxArray {
    T* data;
    unsigned capacity;
    unsigned size;

    __forceinline FxArray(unsigned n) {
        if (n == 0) {
            data = 0;
        } else {
            data = static_cast<T*>(FxAlloc(n * sizeof(T)));
        }
        capacity = n;
        size = 0;
    }

    void FUN_00A17350();
    ~FxArray() { FUN_00A17350(); }
    FxArchive* FUN_00A17400(FxArchive* archive);
};

template<> void FxArray<PhonemeMapEntry>::FUN_00A17350() {
    PhonemeMapEntry* end = data + size;
    for (PhonemeMapEntry* entry = data; entry != end; ++entry) {
        if (entry)
            entry->name.~FxName();
    }
    FxFree(data, capacity * sizeof(PhonemeMapEntry));
    data = 0;
    size = 0;
    capacity = 0;
}

// Serializes phoneme map entries, replacing the array when loading.
// FUNCTION: 0x00A17400
template<> FxArchive* FxArray<PhonemeMapEntry>::FUN_00A17400(FxArchive* archive) {
    if (archive->GetSDKVersion() < 1700 && (archive->mode == 0 || archive->mode == 1)) {
        unsigned version = 0;
        archive->FUN_00A0E2E0(reinterpret_cast<unsigned short*>(&version));
    }

    unsigned count = size;
    archive->FUN_00A0E350(&count);
    bool saving = archive->mode == 4 || archive->mode == 2 || archive->mode == 3;
    if (saving) {
        for (unsigned i = 0; i < count; ++i)
            SerializeEntry(archive, data[i]);
    }
    if (!saving) {
        FxArray tmp(count);
        if (count > 0) {
            PhonemeMapEntry* entry = tmp.data;
            unsigned i = 0;
            do {
                FUN_00A17300(entry);
                SerializeEntry(archive, *entry);
                ++entry;
            } while (++i < count);
        }

        PhonemeMapEntry* oldData = data;
        _WriteBarrier();
        data = tmp.data;
        _WriteBarrier();
        tmp.data = oldData;
        unsigned oldCapacity = capacity;
        capacity = tmp.capacity;
        _WriteBarrier();
        tmp.capacity = oldCapacity;
        unsigned oldSize = size;
        size = count;
        tmp.size = oldSize;
    }
    return archive;
}

} }

