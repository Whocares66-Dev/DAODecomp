#include <math.h>
#include <string.h>

void __cdecl FUN_009E15D0(int,int,int,int,int,int,int,int,int);
struct RefCountedObject;
void __fastcall FUN_00948990(RefCountedObject*);
void __fastcall FUN_009E16E0(int*);
typedef void (__thiscall *Call3)(void*, void*, float, int);
typedef char (__thiscall *Call0)(void*);
typedef void (__thiscall *CallRow)(void*, unsigned, int, int);
void __fastcall FUN_009E2710(void*, int, void*, float, int);
char __fastcall FUN_009E22D0(void*);
void __fastcall FUN_009E1720(void*, int, unsigned, int, int);
typedef void* (__thiscall *GetImage)(void*, int, int);
typedef void (__thiscall *Setup)(void*, void*, float);

template<class T> struct GPoint { T x,y; };
template<class T> struct GRect { T x1,y1,x2,y2; };
class GMatrix2D { public: float M00, unk4, unk8, M10, unk10, unk14; void Transform(GPoint<float>*, const GPoint<float>&) const; void EncloseTransform(GRect<float>*, const GRect<float>&) const; };
__declspec(noinline) void GMatrix2D::Transform(GPoint<float>* out, const GPoint<float>& v) const { out->x = v.x * M00 + unk4 * v.y + unk8; out->y = M10 * v.x + unk10 * v.y + unk14; }
template<class T> __forceinline T minval(T a, T b) { return a < b ? a : b; }
template<class T> __forceinline T maxval(T a, T b) { return a < b ? b : a; }

struct Unknown {
    float m0;
    float m1;
    float m2;
    float m3;
    float m4;
    float m5;
    float m6;
    float m7;
    void Update(float* p);
};

// Updates the paired float fields using the supplied eight-float values.

int __cdecl FUN_0090B0D0(char* dst, unsigned int size, const char* format, ...);

struct MatrixLike {
    float values[8];
    void FUN_00979020(char* dst);
};

// Formats the eight stored floats as a four by two matrix.

struct FourValues { int a, b, c, d; };
// Function uses a four-value record, defaulting its first value to 0x30.

namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }
struct GFxArrayData { void* data; unsigned unk4; unsigned capacity; void FUN_00979560(unsigned); };
// Resizes the allocation according to the capacity flags.

struct VecLike {
    unsigned a, b, c, d;
    float x, y, z, w, q, r;
    VecLike& FUN_00979600(const VecLike& other);
};
// Copies ten components from another value.

namespace GMemory { void* __stdcall Alloc(unsigned int); void __stdcall Free(void*); }
typedef struct {
    int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void** unkC;
    unsigned int unk10;
    void FUN_00979670(unsigned int index);
} Unnamed;
// Allocates a block at the specified index, growing the pointer array as needed.

struct Elem { int flag; unsigned a; int b; unsigned c; int d; };
struct Data { unsigned unk0; unsigned count; Elem elems[1]; };
struct Holder { Data* data; void FUN_00979750(unsigned n); void FUN_00979F50(unsigned* p, unsigned hash); };
__forceinline unsigned Hash(unsigned* p) { return (p[0] >> 6) ^ p[2] ^ p[0]; }
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
void __fastcall FUN_009D78F0(Holder*);
// Resizes the table and reinserts its occupied entries.

struct Value12 { int a, b, c; };
class FUN_00979F00_Class {
public:
    unsigned index;
    unsigned capacity;
    int unk8;
    Value12** blocks;
    void FUN_00979670(unsigned);
    void FUN_00979F00(const Value12& value);
};

// From src/ThirdParty_Scaleform/0x00978020_GMatrix2D_EncloseTransform.cpp
// FUNCTION: 0x00978020
void GMatrix2D::EncloseTransform(GRect<float>* out, const GRect<float>& r) const {
 GPoint<float> p, a,b,c,d;
 p.x=r.x1; p.y=r.y1; Transform(&a,p);
 p.x=r.x2; p.y=r.y1; Transform(&b,p);
 p.x=r.x2; p.y=r.y2; Transform(&c,p);
 p.x=r.x1; p.y=r.y2; Transform(&d,p);
 out->x1=a.x; out->y1=a.y; out->x2=a.x; out->y2=a.y;
 out->x1 = minval(out->x1, b.x);
 out->y1 = minval(out->y1, b.y);
 out->x2 = maxval(b.x, out->x2);
 out->y2 = maxval(b.y, out->y2);
 out->x1 = minval(out->x1, c.x);
 out->y1 = minval(out->y1, c.y);
 out->x2 = maxval(c.x, out->x2);
 out->y2 = maxval(c.y, out->y2);
 out->x1 = minval(out->x1, d.x);
 out->y1 = minval(out->y1, d.y);
 out->x2 = maxval(d.x, out->x2);
 out->y2 = maxval(d.y, out->y2);
}

// From src/ThirdParty_Scaleform/0x00978FC0_FUN_00978FC0.cpp
// FUNCTION: 0x00978FC0
void Unknown::Update(float* p) {
    m1 = p[1] * m0 + m1;
    m3 = p[3] * m2 + m3;
    m5 = p[5] * m4 + m5;
    m7 = p[7] * m6 + m7;
    m0 = p[0] * m0;
    m2 = p[2] * m2;
    m4 = p[4] * m4;
    m6 = p[6] * m6;
}

// From src/ThirdParty_Scaleform/0x00979020_FUN_00979020.cpp
// FUNCTION: 0x00979020
void MatrixLike::FUN_00979020(char* dst) {
    FUN_0090B0D0(dst, 0x200,
        "    *         +\n| %4.4f %4.4f|\n| %4.4f %4.4f|\n| %4.4f %4.4f|\n| %4.4f %4.4f|\n",
        (double)values[0], (double)values[1],
        (double)values[2], (double)values[3],
        (double)values[4], (double)values[5],
        (double)values[6], (double)values[7]);
}

// From src/ThirdParty_Scaleform/0x009790A0_FUN_009790A0.cpp
// FUNCTION: 0x009790A0
int __fastcall FUN_009790A0(float* p)
{
    return p[0] == 1.0f && p[2] == 1.0f && p[4] == 1.0f && p[6] == 1.0f &&
           p[1] == 0.0f && p[3] == 0.0f && p[5] == 0.0f && p[7] == 0.0f;
}

// From src/ThirdParty_Scaleform/0x00979100_ResampleImage.cpp
// FUNCTION: 0x00979100
void __stdcall ResampleImage(int a1,int a2,int a3,int a4,int a5,int a6,int a7,int a8,int mode)
{
    switch (mode) {
    case 0: FUN_009E15D0(a1,a2,a3,a4,a5,a6,a7,a8,0); break;
    case 1: FUN_009E15D0(a1,a2,a3,a4,a5,a6,a7,a8,1); break;
    case 2: FUN_009E15D0(a1,a2,a3,a4,a5,a6,a7,a8,2); break;
    case 3: FUN_009E15D0(a1,a2,a3,a4,a5,a6,a7,a8,3); break;
    }
}

// From src/ThirdParty_Scaleform/0x009793E0_FUN_009793E0.cpp
// FUNCTION: 0x009793E0
void __fastcall FUN_009793E0(char* self, int, char* volatile rows, int* arg) {
    int id = arg[1];
    void* image = (*(GetImage**)*(void**)(*(char**)arg + 12))[6](*(void**)(*(char**)arg + 12), id, 0);
    if (image) {
        float scale = (float)((1536.0 / *(int*)(self + 4)) * 0.5);
        (*(Setup**)image)[6](image, self + 0x10c, scale);
        int* p = (int*)(self + 0x9c);
        FUN_009E16E0(p);
        float factor = (float)(*(int*)(self + 4) / 1536.0);
        ((Call3)FUN_009E2710)(p, self + 0x10c, factor, -1);
        if (FUN_009E22D0(p)) {
            unsigned count = *(int*)(self + 0xf8) - *(int*)(self + 0xf0) + 1;
            int offset = *(int*)(self + 8);
            int x = (int)(float)floor((double)*(float*)(arg + 4)) + offset;
            int y = (int)(float)floor((double)*(float*)(arg + 5)) + offset;
            for (unsigned i = 0; i < count; ++i) { char* row = rows; ((CallRow)FUN_009E1720)((int*)(int* volatile&)p, i, (i + y) * *(int*)(row + 0x1c) + *(int*)(row + 0x20) + x, 1); }
        }
        FUN_00948990((RefCountedObject*)image);
    }
}

// From src/ThirdParty_Scaleform/0x00979510_FUN_00979510.cpp
// FUNCTION: 0x00979510
float __stdcall FUN_00979510(int param_1)
{
    FourValues value;
    value.a = 0x30;
    FourValues* p = *(FourValues **)(param_1 + 0x10);
    if (p != 0)
        value = *(FourValues *)((char *)p + 0x10);
    return (float)value.a * 0.6666666666666666;
}

// From src/ThirdParty_Scaleform/0x00979560_FUN_00979560.cpp
// FUNCTION: 0x00979560
void GFxArrayData::FUN_00979560(unsigned n) {
 unsigned flags = capacity >> 30;
 if (flags) {
  if ((unsigned char)(flags >> 1) & 1) { if (n < (capacity & 0x3fffffff)) return; }
  if ((flags & 1) && !n) return;
 }
 capacity = (capacity & 0xc0000000) | n;
 if (!n) { if (data) GMemory::Free(data); data = 0; }
 else if (data) data = GMemory::Realloc(data, n * 40);
 else { unsigned size = n * 40; data = GMemory::Alloc(size); memset(data, 0, size); }
}

// From src/ThirdParty_Scaleform/0x00979600_FUN_00979600.cpp
// FUNCTION: 0x00979600
VecLike& VecLike::FUN_00979600(const VecLike& other)
{
    a = other.a; b = other.b; c = other.c; d = other.d;
    float y0 = other.y, z0 = other.z, w0 = other.w;
    x = other.x; y = y0; z = z0; w = w0;
    float r0 = other.r;
    q = other.q; r = r0;
    return *this;
}

// From src/ThirdParty_Scaleform/0x00979670_FUN_00979670.cpp
// FUNCTION: 0x00979670
void Unnamed::FUN_00979670(unsigned int index) {
    if (index >= unk8) {
        unsigned int n = unk10 + unk8;
        void** p = (void**)GMemory::Alloc(n * 4);
        if (unkC) {
            memcpy(p, unkC, unk4 * 4);
            if (unkC) GMemory::Free(unkC);
        }
        unk8 += unk10;
        unkC = p;
    }
    unkC[index] = GMemory::Alloc(0xc00);
    ++unk4;
}

// From src/ThirdParty_Scaleform/0x00979750_FUN_00979750.cpp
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

// From src/ThirdParty_Scaleform/0x00979F00_FUN_00979F00.cpp
// FUNCTION: 0x00979F00
void FUN_00979F00_Class::FUN_00979F00(const Value12& value) {
    unsigned slot = index >> 8;
    if (slot >= capacity)
        FUN_00979670(slot);
    Value12* dest = blocks[slot] + (index & 0xff);
    *dest = value;
    ++index;
}
