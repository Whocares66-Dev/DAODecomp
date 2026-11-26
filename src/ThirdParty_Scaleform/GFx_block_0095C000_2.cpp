#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include <string.h>

struct Curve { char pad[12]; float x,y; float* points; unsigned count; char pad2[8]; };
class GFxMorphCharacterDef { public: char pad[0xd0]; Curve* curves; unsigned count; void FUN_0095C640(float*); };
__forceinline float minimum(float a,float b) { return a<b?a:b; }
__forceinline float maximum(float a,float b) { return a>b?a:b; }
__forceinline void bounds(float* b,float x,float y) { b[0]=minimum(b[0],x); b[1]=minimum(b[1],y); b[2]=maximum(b[2],x); b[3]=maximum(b[3],y); }
__forceinline float extremum(float a,float b,float c) { float d=b*2.0-a-c; return d==0.0?-1.0:(b-a)/d; }
__forceinline float lerp(float a,float b,float t) { return (b-a)*t+a; }
__forceinline void evaluate(float* out,float x,float y,float cx,float cy,float* p,float t) {
 float a=lerp(x,cx,t), b=lerp(y,cy,t);
 float ex=lerp(a,lerp(cx,p[2],t),t), ey=lerp(b,lerp(cy,p[3],t),t);
 bounds(out,ex,ey);
}
// Computes the bounds of quadratic curves.

namespace Math {  }
Math::VectorUA4f::VectorUA4f() { x=0.0f; y=0.0f; z=0.0f; w=0.0f; }
namespace GMemory { void __stdcall Free(void*); }
struct GFxArrayData {
 Math::VectorUA4f* data; unsigned size; unsigned capacity;
 void FUN_009229C0(unsigned);
 void FUN_0095CEE0(unsigned);
 __forceinline void ClearCapacity() {
 unsigned mode=capacity >> 30;
 if (mode) {
  if ((unsigned char)(mode >> 1) & 1) { if ((capacity & 0x3fffffff)>0) return; }
  if (mode & 1) return;
 }
 capacity &= 0xc0000000;
 if(data) GMemory::Free(data);
 data=0;
 }
};
// Resizes the array and constructs newly added vectors.

// Scaleform paged-byte cursor: reads the next packed values from a PagedByteReader
// into this object's fields, then splits the flag word at +0x1c.

struct PagedByteDir
{
    char pad0[0xc];
    signed char** pages;
};

class PagedByteReader
{
public:
    PagedByteDir* dir;
    unsigned Read(unsigned idx, int* out);
};

// Stand-in for the caller's class: a PagedByteReader at +0, then the fields the function uses.
class PagedByteCursor : public PagedByteReader
{
public:
    unsigned pos;        // +0x04
    char pad8[0x8];      // +0x08
    int v10;             // +0x10
    int v14;             // +0x14
    int flag18;          // +0x18
    unsigned v1c;        // +0x1c
    unsigned v20;        // +0x20
    unsigned char b24;   // +0x24

    unsigned FUN_0095DEE0(unsigned idx, unsigned* out);
    void FUN_0095E000();
};

template<class T>
struct GPodVector {
    unsigned size;
    unsigned unk04;
    T* data;

    __forceinline const T& operator[](unsigned index) const {
        return data[index];
    }
};

// The caller at 0x009613D0 also uses this decoder at +0x10 in its font.
struct FUN_0095E070_Data {
    const GPodVector<unsigned char>* buffer;

    __forceinline unsigned readSigned(unsigned offset, int* out) const {
        const signed char* cur = reinterpret_cast<const signed char*>(&(*buffer)[offset]);
        int low = *cur;
        if (!(low & 1)) {
            *out = low >> 1;
            return 1;
        }
        *out = (static_cast<signed char>((*buffer)[offset + 1]) << 7) | ((low >> 1) & 0x7f);
        return 2;
    }

    unsigned FUN_0095E070(unsigned offset, unsigned* value);
};

// The four shorts are unpacked by 0x0095F220 and converted by 0x0095F310.
struct FUN_0095F310_Data {
    FUN_0095E070_Data decoder;
    unsigned pos;
    short bounds[4];
    int moveX, moveY;
    unsigned pathsLeft, edgesLeft, edgePos;
    bool inlineEdges;
    void FUN_0095E110();
};

// Reads the start point and locates the edge data for the next glyph contour.

struct PageTable { int pad[3]; unsigned char** pages; };
struct Decoder {
    PageTable* table;
    int decode(unsigned value, unsigned* out);
};
// Returns the number of bytes consumed while decoding one packed value.

struct Font {
    void **vtable;
    char pad04[0x18];
    union { unsigned char flagsByte; volatile unsigned flags; };
};
struct FontState {
    char pad00[0xc];
    Font *font;
    char pad10[0x18];
    short unk28, unk2A;
    unsigned short FUN_0095E7D0(unsigned short);
};
unsigned short __fastcall FUN_0095E7D0(void*, void*, int);
void __cdecl FUN_00917490(char*, const char*, ...);
// Finds hinting characters for a font and reports when none are available.

template<class T, int PageShift>
struct GPodBVector {
    int pad0[3];
    T** pages;
};

typedef GPodBVector<unsigned char, 12> PageStore;

template<class T>
struct GFxCompactedFont {
    int pad0[4];
    T* store;
    int unk14;
    int unk18;
    int count;
    unsigned dataOffset;

    float FUN_0095ED40(unsigned first, unsigned second);
};

static __forceinline unsigned ReadPages(unsigned char** pages, unsigned offset)
{
    unsigned high = pages[(offset + 1) >> 12][(offset + 1) & 0xfff];
    unsigned low = pages[offset >> 12][offset & 0xfff];
    return (high << 8) | low;
}

static __forceinline unsigned ReadWord(PageStore* store, unsigned offset)
{
    return ReadPages(store->pages, offset);
}

// Searches six-byte records for a pair of character codes and returns the signed kerning adjustment.

struct Entry { unsigned short key, value; };
struct Array {
    Entry* data; int size;
    __forceinline Entry& operator[](int i) { return data[i]; }
};
__forceinline void Swap(Entry& a, Entry& b) { Entry t = a; a = b; b = t; }
// Sorts entries by their unsigned 16-bit keys.

struct Data {
 int pad[2]; signed char* bytes;
 __forceinline unsigned Decode(unsigned offset, int& out) const {
  const signed char* b = bytes + offset;
  int v = b[0];
  if (!(v & 1)) { out = v >> 1; return 1; }
  out = (bytes[offset + 1] << 7) | ((v >> 1) & 0x7f); return 2;
 }
};
struct Reader { Data* data; int pos; short values[4]; void FUN_0095F220(int p); };
// Reads four variable-length signed values from the data buffer.

typedef struct { unsigned FUN_0095E230(unsigned, unsigned char*) const; unsigned FUN_0095F3D0(unsigned, int*) const; } Unnamed;
// Decodes a packed set of signed values.

// From src/ThirdParty_Scaleform/0x0095C640_FUN_0095C640.cpp
// FUNCTION: 0x0095C640
void GFxMorphCharacterDef::FUN_0095C640(float* b) {
 b[0]=10000000000.0f; b[1]=10000000000.0f; b[2]=-10000000000.0f; b[3]=-10000000000.0f;
 for(unsigned i=0,n=count;i<n;i++) { Curve& c=curves[i]; float x=c.x,y=c.y; bounds(b,x,y);
 for(unsigned j=0,n=c.count;j<n;j++) { float* p=c.points+j*4; float t=extremum(x,p[0],p[2]);
 if(t>0.0 && t<1.0) { evaluate(b,x,y,p[0],p[1],p,t); }
 t=extremum(y,p[1],p[3]);
 if(t>0.0 && t<1.0) { evaluate(b,x,y,p[0],p[1],p,t); }
 bounds(b,p[2],p[3]); x=p[2]; y=p[3]; }
 }
}

// From src/ThirdParty_Scaleform/0x0095CEE0_FUN_0095CEE0.cpp
// FUNCTION: 0x0095CEE0
void GFxArrayData::FUN_0095CEE0(unsigned n) {
 unsigned old = size; unsigned count = capacity & 0x3fffffff;
 size=n;
 if(!n) ClearCapacity();
 else if(n>count || n<=count/2) FUN_009229C0(n+n/4);
 for(unsigned i=old;i<n;++i) { Math::VectorUA4f* p=data+i; if(p) p->VectorUA4f::VectorUA4f(); }
}

// From src/ThirdParty_Scaleform/0x0095E000_FUN_0095E000.cpp
// FUNCTION: 0x0095E000
void PagedByteCursor::FUN_0095E000()
{
    if (flag18 != 0)
    {
        pos += Read(pos, &v10);
        pos += Read(pos, &v14);
        pos += FUN_0095DEE0(pos, &v1c);
        v20 = pos;
        b24 = 1;
        if (v1c & 1)
        {
            unsigned u = v1c >> 1;
            v20 = u;
            v20 += FUN_0095DEE0(u, &v1c);
            b24 = 0;
        }
        v1c = v1c >> 1;
    }
}

// From src/ThirdParty_Scaleform/0x0095E110_FUN_0095E110.cpp
// FUNCTION: 0x0095E110
void FUN_0095F310_Data::FUN_0095E110() {
    if (pathsLeft) {
        pos += decoder.readSigned(pos, &moveX);
        pos += decoder.readSigned(pos, &moveY);

        pos += decoder.FUN_0095E070(pos, &edgesLeft);
        edgePos = pos;
        inlineEdges = true;
        if (edgesLeft & 1) {
            edgePos = edgesLeft >> 1;
            edgePos += decoder.FUN_0095E070(edgePos, &edgesLeft);
            inlineEdges = false;
        }
        edgesLeft >>= 1;
    }
}

// From src/ThirdParty_Scaleform/0x0095E1D0_FUN_0095E1D0.cpp
// FUNCTION: 0x0095E1D0
int Decoder::decode(unsigned value, unsigned* out) {
    unsigned first = table->pages[value >> 12][value & 0xfff];
    if ((first & 1) == 0) {
        *out = first >> 1;
        return 1;
    }
    unsigned second = table->pages[(value + 1) >> 12][(value + 1) & 0xfff];
    *out = (second << 7) | (first >> 1);
    return 2;
}

// From src/ThirdParty_Scaleform/0x0095E830_FUN_0095E830.cpp
// FUNCTION: 0x0095E830
void __fastcall FUN_0095E830(FontState *self, void*, char *log)
{
    if (self->font && !self->unk28 && !self->unk2A) {
        char upper[] = "HEFTUVWXZ";
        char lower[] = "zxvwy";
        char *p = upper;
        while (*p) {
            unsigned short a = self->FUN_0095E7D0((unsigned char)*p);
            if (a) {
                p = lower;
                while (*p) {
                    unsigned short b = self->FUN_0095E7D0((unsigned char)*p);
                    if (b) {
                        self->unk2A = a;
                        self->unk28 = b;
                        return;
                    }
                    ++p;
                }
                break;
            }
            ++p;
        }
    }
    if (log) {
        Font *font = self->font;
        const char *italic = (font->flagsByte & 1) ? " Italic" : "";
        const char *bold = ((unsigned char)(font->flags >> 1) & 1) ? " Bold" : "";
        
        FUN_00917490(log + 0x14, "Warning: Font '%s%s%s': No hinting chars (any of 'HEFTUVWXZ' and 'zxvwy'). Auto-Hinting is disabled\n", ((const char* (__thiscall *)(Font*))font->vtable[14])(font), bold, italic);
    }
    self->unk2A = -1;
    self->unk28 = -1;
}

// From src/ThirdParty_Scaleform/0x0095EC40_FUN_0095EC40.cpp
// FUNCTION: 0x0095EC40
int __fastcall FUN_0095EC40(int* self, void*, unsigned short key)
{
    int high = self[5] - 1;
    int low = 0;
    if (high >= 0) {
        unsigned base = self[6];
        unsigned char** pages = *(unsigned char***)(self[4] + 12);
        do {
            int mid = (low + high) / 2;
            unsigned pos = base + mid * 8;
            unsigned int value = (pages[(pos + 1) >> 12][(pos + 1) & 4095] << 8) | pages[pos >> 12][pos & 4095];
            if (key == value) return mid;
            if (key < value) high = mid - 1;
            else low = mid + 1;
        } while (low <= high);
    }
    return -1;
}

// From src/ThirdParty_Scaleform/0x0095ED40_FUN_0095ED40.cpp
// FUNCTION: 0x0095ED40
template<> float GFxCompactedFont<PageStore>::FUN_0095ED40(unsigned first, unsigned second)
{
    int high = count - 1;
    int low = 0;
    if (low <= high) {
        unsigned base = dataOffset;
        unsigned char** cachedPages = store->pages;
        while (low <= high) {
            int mid = (low + high) / 2;
            unsigned offset = base + mid * 6;
            unsigned key1 = ReadWord((PageStore* volatile&)store, offset);
            unsigned key2 = ReadPages(cachedPages, offset + 2);
            if (key1 == first && key2 == second) {
                PageStore* source = store;
                unsigned at = offset + 4;
                unsigned hi = source->pages[(at + 1) >> 12][(at + 1) & 0xfff];
                unsigned lo = source->pages[at >> 12][at & 0xfff];
                return (float)(short)((hi << 8) | lo);
            }

            bool less = first != key1 ? first < key1 : second < key2;
            if (less)
                high = mid - 1;
            else
                low = mid + 1;
        }
    }
    return 0.0f;
}

// From src/ThirdParty_Scaleform/0x0095EFC0_FUN_0095EFC0.cpp
// FUNCTION: 0x0095EFC0
void FUN_0095EFC0(Array* a, int unused, int end) {
    int stack[80];
    if (!end) end = a->size;
    if (end >= 2) {
        int* top = stack; int start = 0; int left, right;
        do {
            if (end - start > 9) {
                int mid = (end - start) / 2 + start;
                Swap((*a)[start], (*a)[mid]);
                right = end - 1; left = start + 1;
                if ((*a)[right].key < (*a)[left].key) Swap((*a)[right], (*a)[left]);
                if ((*a)[start].key < (*a)[left].key) Swap((*a)[start], (*a)[left]);
                if ((*a)[right].key < (*a)[start].key) Swap((*a)[right], (*a)[start]);
                for (;;) {
                    do { ++left; } while ((*a)[left].key < (*a)[start].key);
                    do { --right; } while ((*a)[start].key < (*a)[right].key);
                    if (left > right) break;
                    Swap((*a)[left], (*a)[right]);
                }
                Swap((*a)[start], (*a)[right]);
                if (right - start > end - left) { top[0] = start; top[1] = right; start = left; }
                else { top[0] = left; top[1] = end; end = right; }
                top += 2;
                continue;
            }
            left = start + 1; right = start;
            for (; left < end; right = left, ++left) {
                Entry* data = a->data;
                Entry* p = data + right;
                while (p[1].key < p[0].key) {
                    Swap(p[1], p[0]);
                    if (right == start) break;
                    --right; data = a->data; p = data+right;
                }
            }
            if (top <= stack) break;
            top -= 2; end = top[1]; start = top[0];
        } while (true);
    }
}

// From src/ThirdParty_Scaleform/0x0095F220_FUN_0095F220.cpp
// FUNCTION: 0x0095F220
void Reader::FUN_0095F220(int p) {
 Data* d = data; pos=p;
 int v;
 pos += d->Decode(pos, v); values[0]=(short)v;
 pos += d->Decode(pos, v); values[1]=(short)v;
 pos += d->Decode(pos, v); values[2]=(short)v;
 pos += d->Decode(pos, v); values[3]=(short)v;
}

// From src/ThirdParty_Scaleform/0x0095F3D0_FUN_0095F3D0.cpp
// FUNCTION: 0x0095F3D0
unsigned Unnamed::FUN_0095F3D0(unsigned pos, int* p) const {
 unsigned char b[10];
 unsigned r=FUN_0095E230(pos,b);
 switch(b[0]&15) {
 case 0: p[0]=0; p[1]=((signed char)b[1]<<4)|(b[0]>>4); break;
 case 1: p[0]=0; p[1]=(((signed char)b[2]<<8)|b[1])<<4|(b[0]>>4); break;
 case 2: p[0]=1; p[1]=((signed char)b[1]<<4)|(b[0]>>4); break;
 case 3: p[0]=1; p[1]=(((signed char)b[2]<<8)|b[1])<<4|(b[0]>>4); break;
 case 4: p[0]=2; p[1]=((signed char)(b[1]<<6)|(b[0]>>2))>>2; p[2]=(signed char)b[1]>>2; break;
 case 5: p[0]=2; p[1]=((signed char)(b[1]<<2)<<2)|(b[0]>>4); p[2]=(b[1]>>6)|((signed char)b[2]<<2); break;
 case 6: p[0]=2; p[1]=(((signed char)(b[2]<<6)<<2)|b[1])<<4|(b[0]>>4); p[2]=(b[2]>>2)|((signed char)b[3]<<6); break;
 case 7: p[1]=(((signed char)(b[2]<<2)<<6)|b[1])<<4|(b[0]>>4); p[0]=2; p[2]=((((signed char)b[4]<<8)|b[3])<<2)|(b[2]>>6); break;
 case 8: p[1]=((signed char)(b[1]<<7)|(b[0]>>1))>>3; p[2]=(signed char)(b[1]<<2)>>3; p[0]=3; p[3]=((b[1]>>3)|(signed char)(b[2]<<5))>>3; p[4]=(signed char)b[2]>>3; break;
 case 9: p[1]=((signed char)(b[1]<<5)|(b[0]>>3))>>1; p[2]=((b[1]>>2)|(signed char)(b[2]<<6))>>1; p[0]=3; p[3]=((b[2]>>1)|(signed char)(b[3]<<7))>>1; p[4]=(signed char)b[3]>>1; break;
 case 10: p[0]=3; p[1]=((signed char)(b[1]<<3)<<1)|(b[0]>>4); p[2]=((signed char)(b[2]<<2)<<1)|(b[1]>>5); p[3]=((signed char)(b[3]<<1)<<1)|(b[2]>>6); p[4]=(b[3]>>7)|((signed char)b[4]<<1); break;
 case 11: p[0]=3; p[1]=((signed char)(b[1]<<1)<<3)|(b[0]>>4); p[2]=(((signed char)(b[3]<<6)<<2)|b[2])<<1|(b[1]>>7); p[3]=((signed char)(b[4]<<3)<<3)|(b[3]>>2); p[4]=(b[4]>>5)|((signed char)b[5]<<3); break;
 case 12: p[0]=3; p[1]=(((signed char)(b[2]<<7)<<1)|b[1])<<4|(b[0]>>4); p[2]=((signed char)(b[3]<<2)<<5)|(b[2]>>1); p[3]=(((signed char)(b[5]<<5)<<3)|b[4])<<2|(b[3]>>6); p[4]=(b[5]>>3)|((signed char)b[6]<<5); break;
 case 13: p[0]=3; p[1]=(((signed char)(b[2]<<5)<<3)|b[1])<<4|(b[0]>>4); p[2]=(((signed char)(b[4]<<6)<<2)|b[3])<<5|(b[2]>>3); p[3]=(((signed char)(b[6]<<7)<<1)|b[5])<<6|(b[4]>>2); p[4]=(b[6]>>1)|((signed char)b[7]<<7); break;
 case 14: p[0]=3; p[1]=(((signed char)(b[2]<<3)<<5)|b[1])<<4|(b[0]>>4); p[2]=(((signed char)(b[4]<<2)<<6)|b[3])<<3|(b[2]>>5); p[3]=(((signed char)(b[6]<<1)<<7)|b[5])<<2|(b[4]>>6); p[4]=((((signed char)b[8]<<8)|b[7])<<1)|(b[6]>>7); break;
 case 15: p[0]=3; p[1]=(((signed char)(b[2]<<1)<<7)|b[1])<<4|(b[0]>>4); p[2]=(((((signed char)(b[5]<<6)<<2)|b[4])<<8)|b[3])<<1|(b[2]>>7); p[3]=(((signed char)(b[7]<<3)<<5)|b[6])<<6|(b[5]>>2); p[4]=((((signed char)b[9]<<8)|b[8])<<3)|(b[7]>>5); break;
 }
 return r;
}
