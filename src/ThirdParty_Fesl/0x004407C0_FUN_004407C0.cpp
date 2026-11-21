#include <intrin.h>
struct Elem { int data[8]; };
struct FeslAlloc { void FUN_0041CEC0(void*, int); };
struct FeslVector { Elem* first; Elem* last; Elem* cap; FeslAlloc alloc; void FUN_00438ED0(Elem*, Elem*); };
extern int DAT_00AE8840, DAT_00AE56F8;
char* FUN_0043CBE0(char*, char*, char*);
namespace Fesl { struct FeslDate { char pad[0x40]; char* first; char* last; void FUN_004407C0(); }; }
// Removes inactive 0x88-byte records from the range.
// FUNCTION: 0x004407C0
void Fesl::FeslDate::FUN_004407C0() {
    char* p = first;
    while (p != last) {
        if (!p[0x84]) {
            char* next = p + 0x88;
            if (next < last) FUN_0043CBE0(next,last,p);
            last -= 0x88;
            char* q = last;
            *(int**)(q+0x78) = &DAT_00AE8840; _ReadWriteBarrier();
            *(int**)(q+0x10) = &DAT_00AE56F8;
            FeslVector* v = (FeslVector*)(q+0x14);
            v->FUN_00438ED0(v->first,v->last);
            if (v->first) v->alloc.FUN_0041CEC0(v->first, (v->cap-v->first)*32);
            char* s = *(char**)q;
            int n = *(char**)(q+8)-s;
            if (n>1 && s) ((FeslAlloc*)(q+12))->FUN_0041CEC0(s,n);
        } else p += 0x88;
    }
}


