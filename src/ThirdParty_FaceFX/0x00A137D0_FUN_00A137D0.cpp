template<class T> __forceinline void Swap(T& a, T& b) { T t = a; a = b; b = t; }
typedef unsigned size_t;
inline void* operator new(size_t, void* p) { return p; }
void operator delete(void*, void*);
namespace OC3Ent { namespace Face { void* FxAlloc(unsigned); void FxFree(void*, unsigned); } }
struct Archive { unsigned pad; unsigned mode; unsigned pad2[2]; unsigned GetDword_0x10(); __forceinline bool IsSaving() const { return mode == 4 || mode == 2 || mode == 3; } void FUN_00A0E2E0(unsigned*); void FUN_00A0E350(unsigned*); };
struct Entry { void* data; unsigned size, capacity; Entry(unsigned n = 0) : data(n ? OC3Ent::Face::FxAlloc(n) : 0), size(n), capacity(0) {} void FUN_00A08E60(Archive*); };
void FUN_00A133A0(Entry*, Entry*);
struct Array { Entry* data; unsigned capacity, size; __forceinline Array(unsigned n) { if (n == 0) data = 0; else data = (Entry*)OC3Ent::Face::FxAlloc(n * sizeof(Entry)); capacity = n; size = 0; } ~Array() { FUN_00A133A0(data, data + size); OC3Ent::Face::FxFree(data, capacity * 12); } };
struct FaceFXArray { Entry* data; unsigned capacity, size; Archive* FUN_00A137D0(Archive*); };
// Serializes an array of entries through an archive.
// FUNCTION: 0x00A137D0
Archive* FaceFXArray::FUN_00A137D0(Archive* ar) {
    if (ar->GetDword_0x10() < 0x6a4 && (ar->mode == 0 || ar->mode == 1)) { unsigned x = 0; ar->FUN_00A0E2E0(&x); }
    unsigned count = size;
    ar->FUN_00A0E350(&count);
    if (ar->IsSaving()) {
        for (unsigned i = 0; i < count; ++i) data[i].FUN_00A08E60(ar);
    } else {
        Array tmp(count);
        for (unsigned i = 0; i < count; ++i) {
            Entry* p = tmp.data + i;
            new (p) Entry;
            p->FUN_00A08E60(ar);
        }
        tmp.size = count;
        Swap(data, tmp.data);
        Swap(capacity, tmp.capacity);
        Swap(size, tmp.size);
    }
    return ar;
}

