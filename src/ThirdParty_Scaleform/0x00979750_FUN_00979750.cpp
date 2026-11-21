#include <math.h>
struct Elem { int flag; unsigned a; int b; unsigned c; int d; };
struct Data { unsigned unk0; unsigned count; Elem elems[1]; };
struct Holder { Data* data; void FUN_00979750(unsigned n); void FUN_00979F50(unsigned* p, unsigned hash); };
__forceinline unsigned Hash(unsigned* p) { return (p[0] >> 6) ^ p[2] ^ p[0]; }
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
void __fastcall FUN_009D78F0(Holder*);
// Resizes the table and reinserts its occupied entries.
// FUNCTION: 0x00979750
void Holder::FUN_00979750(unsigned n) {
    if (n <= 0) { FUN_009D78F0(this); return; }
    unsigned size;
    if (n < 8) size = 8;
    else {
        float a = (float)log((float)(n-1));
        float b = (float)(a / 0.6931471824645996);
        float c = (float)(b + 1.0);
        size = 1 << (unsigned)c;
    }
    Holder h; h.data = 0;
    h.data = (Data*)GMemory::Alloc(size * 20 + 8);
    h.data->unk0 = 0;
    h.data->count = size - 1;
    for (unsigned i = 0; i < size; ++i) h.data->elems[i].flag = -2;
    if (data) {
        unsigned count = data->count;
        for (unsigned i = 0; i <= count; ++i) {
            Elem* e = &data->elems[i];
            if (e->flag != -2) {
                h.FUN_00979F50(&e->a, Hash(&e->a));
                e->flag = -2;
            }
        }
        GMemory::Free(data);
    }
    data = h.data;
}




