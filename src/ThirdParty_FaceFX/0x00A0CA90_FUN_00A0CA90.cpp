#include <intrin.h>
namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned); } }
struct FaceFXObject { unsigned GetDword_0x10(); void* FUN_00A0E2E0(void*); };
struct FxTicker { int unk0, unk4; FxTicker* FUN_00A0E350(int); };
struct Element { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(FxTicker*); char pad[28]; __forceinline void Serialize(FxTicker* ar) { f3(ar); } };
void __cdecl FUN_00A0C740(Element*);
namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned); } }
// Destroys the elements and frees their backing storage.
// Matched helper.
void __fastcall FUN_00A140E0(void* data)
{
    unsigned* fields = (unsigned*)data;
    char* end = (char*)fields[0] + fields[2] * 32;
    for (char* p = (char*)fields[0]; p != end; p += 32) {
        if (p) ((void (__thiscall *)(void*, int))(*(void***)p)[2])(p, 0);
    }
    OC3Ent::Face::FxFree((void*)fields[0], fields[1] * 32);
    fields[0] = 0;
    fields[2] = 0;
    fields[1] = 0;
}

template<class T> __forceinline void swapValue(T& a,T& b) { T t=a; a=b; b=t; }
__forceinline void swapValue(Element*& a, Element*& b) { Element* t=a; _WriteBarrier(); a=b; _WriteBarrier(); b=t; }
struct Array { Element* data; unsigned capacity, size; __forceinline Array(unsigned n) { if(n == 0) data=0; else data=(Element*)OC3Ent::Face::FxAlloc(n*32); capacity=n; size=0; } ~Array() { FUN_00A140E0(this); } };
// Serializes the elements of an array through the supplied archive.
// FUNCTION: 0x00A0CA90
FxTicker* __fastcall FUN_00A0CA90(Array* self, void*, FxTicker* ar) {
    if (((FaceFXObject*)ar)->GetDword_0x10() < 0x6a4 && (ar->unk4 == 0 || ar->unk4 == 1)) {
        int zero = 0;
        ((FaceFXObject*)ar)->FUN_00A0E2E0(&zero);
    }
    unsigned count = self->size;
    ar->FUN_00A0E350((int)&count);
bool saving=ar->unk4 == 4 || ar->unk4 == 2 || ar->unk4 == 3; if(saving) {
        for (unsigned i=0; i<count; ++i) self->data[i].Serialize(ar);
} if(!saving) {
        Array tmp(count);
        if (count > 0) {
            Element* current = tmp.data;
            unsigned i=0;
            do { FUN_00A0C740(current); current->f3(ar); ++i; ++current; } while(i<count);
        }
        swapValue(self->data,tmp.data);
        swapValue(self->capacity,tmp.capacity);
        unsigned n = self->size; self->size = count; tmp.size = n;
}
    return ar;
}
