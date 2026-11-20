struct Elem { int data[8]; };
void* __stdcall FUN_0041CE80(unsigned, int);
void __stdcall FUN_0041CEC0(void*, int);
void __stdcall FUN_00438ED0(Elem*, Elem*);
struct Allocator {};
struct FeslArray;

// These stateless callees ignore ECX, but the original calls still pass the
// allocator or container there. Preserve that call-site ABI without changing
// their already-matched free-function declarations.
typedef void* (__thiscall *AllocateCall)(Allocator*, unsigned, int);
typedef void (__thiscall *DeallocateCall)(Allocator*, void*, int);
typedef void (__thiscall *DestroyRangeCall)(FeslArray*, Elem*, Elem*);
struct Iterator { Elem* p; Iterator(const Iterator&); };
Iterator FUN_00438A30(Elem*, Elem*, Elem*, unsigned);
struct FeslArray {
    Elem* first; Elem* last; Elem* end; Allocator allocator;
    void FUN_00439D00(unsigned n);
};
// Grows the storage and copies its elements.
// FUNCTION: 0x00439D00
void FeslArray::FUN_00439D00(unsigned n) {
    unsigned count = n;
    Elem* old = first;
    if (count > (unsigned)(end - old)) {
        Elem* oldlast = last;
        Elem* p = count ? (Elem*)reinterpret_cast<AllocateCall>(FUN_0041CE80)(&allocator, count * sizeof(Elem), 0) : 0;
        FUN_00438A30(old, oldlast, p, (volatile unsigned&)n);
        reinterpret_cast<DestroyRangeCall>(FUN_00438ED0)(this, first, last);
        if (first) reinterpret_cast<DeallocateCall>(FUN_0041CEC0)(&allocator, first, (end - first) * sizeof(Elem));
        last = p + (last - first);
        end = p + count;
        first = p;
    }
}
