namespace GMemory { void* __stdcall Alloc(unsigned int); }
template<class T> struct GArrayDataBase {
    T* data; unsigned size; unsigned capacity;
    GArrayDataBase() : data(0), size(0), capacity(0) {}
    void* operator new(unsigned n) { return GMemory::Alloc(n); }
    void Resize(unsigned);
};
typedef struct {
    char pad0[0x20]; bool unk20; void* unk24;
    void FUN_00963930(void*);
} ScaleformObject;
// Adds an item, converting a single item into an array when necessary.
// FUNCTION: 0x00963930
void ScaleformObject::FUN_00963930(void* item) {
    void* old = unk24;
    if (old) {
        if (!unk20) {
            GArrayDataBase<void*>* a = new GArrayDataBase<void*>;
            unk24 = a;
            if (!a) return;
            unsigned n = a->size + 1;
            a->Resize(n);
            a->data[n-1] = old;
            unk20 = true;
        }
        GArrayDataBase<void*>* a = (GArrayDataBase<void*>*)unk24;
        unsigned n = a->size + 1;
        a->Resize(n);
        a->data[n-1] = item;
    } else unk24 = item;
}



