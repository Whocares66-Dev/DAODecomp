#include <string.h>

unsigned __fastcall FUN_0095DEE0(unsigned char****, void*, unsigned, unsigned*);
unsigned __fastcall FUN_0095E230(unsigned char****, void*, unsigned, unsigned char*);
typedef unsigned (__thiscall *ReadLength)(unsigned char****, unsigned, unsigned*);
typedef unsigned (__thiscall *ReadRecord)(unsigned char****, unsigned, unsigned char*);

extern unsigned char DAT_00B55070[];
struct Matrix { float a,b,c,d,e,f; };
__forceinline void apply(Matrix* m, float* x, float* y) { float a=*x, b=*y; *x=b*m->b+a*m->a+m->c; *y=b*m->e+m->d*a+m->f; }
static struct {
 char pad[0x38]; Matrix first; char pad50[0x18]; float x0,y0,x1,y1; Matrix last;
 // Transforms a point through three affine matrices, selecting the middle matrix by region.

// From src/ThirdParty_Scaleform/0x009D42A0_FUN_009D42A0.cpp
// FUNCTION: 0x009D42A0
 __declspec(noinline) void FUN_009D42A0(float* x, float* y) {
  apply(&first,x,y);
  int c1=*x>x1; int c2=y1<*y; int c3=*x<x0; int c4=*y<y0; unsigned i=(((c4*2 | c3)*2 | c2)*2 | c1);
  Matrix* m=(Matrix*)((char*)this+(DAT_00B55070[i]+6)*24);
  apply(m,x,y);
  apply(&last,x,y);
 }
} object;
void use(float* x, float* y) { object.FUN_009D42A0(x,y); }

// From src/ThirdParty_Scaleform/0x009D5830_FUN_009D5830.cpp
// FUNCTION: 0x009D5830
void __fastcall FUN_009D5830(void* p)
{
    *(float*)((char*)p + 0x3c) = 1.0f;
    *(int*)((char*)p + 8) = 0;
    *(float*)((char*)p + 0x40) = 1.0f;
    *(int*)((char*)p + 0x1c) = 0;
    *(int*)((char*)p + 0x30) = 0;
    *(float*)((char*)p + 0x44) = 0.0f;
    *(int*)((char*)p + 0x34) = 0x7fffffff;
    *(float*)((char*)p + 0x48) = 0.0f;
    *(int*)((char*)p + 0x38) = (int)0x80000001;
}

// From src/ThirdParty_Scaleform/0x009D69C0_FUN_009D69C0.cpp
// FUNCTION: 0x009D69C0
void __fastcall FUN_009D69C0(int* self, void*, int* item) {
 int* r = *(int**)(*self + 0x14);
 (*(void (__thiscall **)(int*, int))(*r + 0x68))(r, self[0x11] != 0);
 if ((unsigned)self[0x11] < 64) self[self[0x11] + 0x12] = (int)item;
 ++self[0x11]; ++self[0x10]; ++self[0xf];
 (*(void (__thiscall **)(int*, int))(*r + 0x28))(r, (*(int (__thiscall **)(int*))(*item + 0x10))(item));
 (*(void (__thiscall **)(int*, int*))(*item + 0x60))(item, self);
 (*(void (__thiscall **)(int*))(*r + 0x2c))(r);
 --self[0xf];
 (*(void (__thiscall **)(int*))(*r + 0x6c))(r);
}

// From src/ThirdParty_Scaleform/0x009D6A40_FUN_009D6A40.cpp
// FUNCTION: 0x009D6A40
void __fastcall FUN_009D6A40(int* p)
{
    if (--p[17] == 0) {
        int* object = *(int**)(*p + 0x14);
        ((void (__thiscall *)(int*))(*(int**)object)[28])(object);
        p[16] = 0;
    }
}

// From src/ThirdParty_Scaleform/0x009D7110_FUN_009D7110.cpp
// FUNCTION: 0x009D7110
bool FUN_009D7110(unsigned short* a, unsigned short* b)
{
    return *a == *b ? a[1] < b[1] : *a < *b;
}

// From src/ThirdParty_Scaleform/0x009D7590_FUN_009D7590.cpp
// FUNCTION: 0x009D7590
void __fastcall FUN_009D7590(void* param)
{
    *(int*)((char*)param + 0x20) = 0;
    *(int*)((char*)param + 0x34) = 0;
}

// From src/ThirdParty_Scaleform/0x009D76C0_FUN_009D76C0.cpp
// FUNCTION: 0x009D76C0
bool __fastcall FUN_009D76C0(unsigned char**** self, void* unused, unsigned pos, unsigned char**** other, unsigned otherPos)
{
    struct { unsigned len2, len1; } lengths;
    unsigned char a[12], b[12];
    struct { unsigned char**** p; unsigned char**** q; } readers;
    readers.p = (unsigned char****)((char*)self + 0x14);
    
    unsigned start = ((ReadLength)FUN_0095DEE0)(readers.p, pos, &lengths.len1) + pos;
    readers.q = (unsigned char****)((char*)other + 0x14);
    unsigned start2 = ((ReadLength)FUN_0095DEE0)(readers.q, otherPos, &lengths.len2) + otherPos;
    if (lengths.len1 != lengths.len2) return false;
    lengths.len1 >>= 1;
    while (lengths.len1--) {
        unsigned n = ((ReadRecord)FUN_0095E230)(readers.p, start, a);
        lengths.len2 = ((ReadRecord)FUN_0095E230)(readers.q, start2, b);
        if (n != lengths.len2 || memcmp(a, b, n)) return false;
        start += n;
        start2 += lengths.len2;
    }
    return true;

}

// From src/ThirdParty_Scaleform/0x009D7A10_FUN_009D7A10.cpp
// FUNCTION: 0x009D7A10
void __fastcall FUN_009D7A10(void* self, void*, unsigned int pos, unsigned int value)
{

    (*(unsigned char***)((char*)*(void**)self + 12))[pos >> 12][pos & 0xfff] = (unsigned char)value;
    (*(unsigned char***)((char*)*(void**)self + 12))[(pos + 1) >> 12][(pos + 1) & 0xfff] = (unsigned char)(value >> 8);
    (*(unsigned char***)((char*)*(void**)self + 12))[(pos + 2) >> 12][(pos + 2) & 0xfff] = (unsigned char)(value >> 16);
    (*(unsigned char***)((char*)*(void**)self + 12))[(pos + 3) >> 12][(pos + 3) & 0xfff] = (unsigned char)(value >> 24);
}
