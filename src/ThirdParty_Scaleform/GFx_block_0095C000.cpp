#include "GFxScale9GridInfo.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "ResourceHandle.h"

typedef unsigned char Byte;
extern unsigned char DAT_00B4CC8C[];
typedef int (__thiscall *FindFn)(void*, int);
typedef void (__thiscall *GetFn)(void*, int, void*);

struct GFxCharacter { char pad[0x6a]; unsigned char flags; GFxScale9GridInfo* GetScale9GridInfo(float); };
struct Rect { float x1,y1,x2,y2; __forceinline bool Contains(const float* p) const { if(!(p[0] <= x2) || !(p[0] >= x1) || !(p[1] <= y2) || !(p[1] >= y1)) return false; return true; } };
extern "C" void FUN_009D43F0();
extern "C" void FUN_009D4EB0();
typedef void (__thiscall *PrepareGrid)(GFxScale9GridInfo*);
typedef Rect* (__thiscall *TransformBounds)(GFxScale9GridInfo*, Rect*, const Rect*);
struct FUN_00945FA0_Param1;
void FUN_00945FA0(FUN_00945FA0_Param1*, GFxScale9GridInfo*);
struct ScaleformSettings00947160 { int data[20]; };
ScaleformSettings00947160* __fastcall FUN_00947160(ScaleformSettings00947160*);
struct Wrapper { int data[20]; void FUN_009D5810(float); char FUN_009D5DC0(float,float,bool); };
void __fastcall FUN_009D5830(void*);
struct Owner_0095BB00 { char data[0x20]; char flag; char pad[3]; void FUN_0095BB00(Wrapper*); };
struct FUN_009D0C90 { void Dispose(); };
struct BoundsInterface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(Rect*); };
struct GFxMorphCharacterDef { char pad0[0x10]; BoundsInterface bounds; Rect rect; char pad24[0x18]; unsigned char flags; char pad3d[0x93]; Owner_0095BB00* items; unsigned count; char FUN_0095C3E0(float*, bool, GFxCharacter*); };
// Tests a point against the morph bounds and shape geometry.

// Stand-in for the record array (data pointer at +0, count at +4, 16-byte records).
struct Block16 {
    int* data;
    unsigned int count;
    void FUN_0095CEE0(unsigned int n);
    void FUN_0095D130(Block16* src);
};

// Resizes this to src's count, then copies src's 16-byte records into this.

struct Embedded { void FUN_0095CEE0(int); };
struct Object { int unk0, unk4, unk8; float unkC, unk10; Embedded embedded; void FUN_0095D190(float, float, int, int, int); };

struct Entry {
    int pad[10];
    void FUN_009CEDB0(const void*);
};
struct Container {
    Entry* data;
    int count;
    void FUN_009478A0(int);
    void FUN_0095D1C0(const void* source);
};

struct Obj {
    int pad0[5];
    int unk14;
    int unk18;
    int unk1C;
    unsigned char unk20;
    void FUN_0095D190(float, float, int, int, int);
};

// Clears fields and initializes the object with zero arguments.

struct RefPayload { int count; GFxResource* object; };
struct RefInput { void*** base; RefPayload* payload; };
class ResourceRef { public: void* vtable; int unk4; GFxResource* unk8; void Assign(const RefInput& other); };

struct PageTable {
    int pad0[3];
    unsigned char** pages;
};

struct Reader {
    PageTable* object;
    unsigned GetByte(unsigned index) const;
};

// Reads a 1- or 2-byte packed value from a paged byte table: the page for idx>>12 is
// looked up through this->dir->pages, the byte at idx&0xfff is sign-extended.
// Returns the number of bytes used (1 or 2), storing the value in *out.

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

struct Buffer {
    int unk0;
    int unk4;
    unsigned char* unk8;

    __forceinline const unsigned char& operator[](unsigned index) const {
        return unk8[index];
    }
};

// Decodes a little-endian unsigned integer whose low two header bits encode its byte count.

// From src/ThirdParty_Scaleform/0x0095C3E0_FUN_0095C3E0.cpp
// FUNCTION: 0x0095C3E0
char GFxMorphCharacterDef::FUN_0095C3E0(float* point, bool shape, GFxCharacter* character) {
 GFxScale9GridInfo* grid = 0;
 if (character && (character->flags & 1)) { grid = character->GetScale9GridInfo(1.0f); if (grid) reinterpret_cast<PrepareGrid>(FUN_009D43F0)(grid); }
 Rect r; r.x1 = rect.x1; r.y1 = rect.y1; r.x2 = rect.x2; r.y2 = rect.y2;
 if (!(flags & 0x10)) bounds.f5(&r);
 if (grid) { Rect tmp; Rect* p = reinterpret_cast<TransformBounds>(FUN_009D4EB0)(grid, &tmp, &r); float y=p->y1, x2=p->x2, y2=p->y2; r.x1=p->x1; r.y1=y; r.x2=x2; r.y2=y2; }
 if (!r.Contains(point)) { if(grid) grid->Release(); return false; } {
  if (!shape) { if(grid) grid->Release(); return true; }
  Wrapper wrapper; FUN_00947160((ScaleformSettings00947160*)&wrapper); wrapper.FUN_009D5810(10.0f);
  for (unsigned i=0; i<count; ++i) { if (items[i].flag) { if(grid) FUN_00945FA0((FUN_00945FA0_Param1*)&wrapper, grid); if(wrapper.FUN_009D5DC0(point[0],point[1],false)) { ((FUN_009D0C90*)((char*)&wrapper+0x1c))->Dispose(); ((FUN_009D0C90*)((char*)&wrapper+8))->Dispose(); if(grid) grid->Release(); return true; } FUN_009D5830(&wrapper); } else items[i].FUN_0095BB00(&wrapper); }
  if(grid) FUN_00945FA0((FUN_00945FA0_Param1*)&wrapper,grid);
  char result=wrapper.FUN_009D5DC0(point[0],point[1],false); ((FUN_009D0C90*)((char*)&wrapper+0x1c))->Dispose(); ((FUN_009D0C90*)((char*)&wrapper+8))->Dispose(); if(grid) grid->Release(); return result;
 }
 if(grid) grid->Release(); return false;
}

// From src/ThirdParty_Scaleform/0x0095D130_FUN_0095D130.cpp
// FUNCTION: 0x0095D130
void Block16::FUN_0095D130(Block16* src) {
    FUN_0095CEE0(src->count);
    unsigned int i = 0;
    if (count > 0) {
        int off = 0;
        do {
            int* s = (int*)((char*)src->data + off);
            int* t = (int*)((char*)data + off);
            t[0] = s[0];
            t[1] = s[1];
            t[2] = s[2];
            i++;
            t[3] = s[3];
            off += 16;
        } while (i < count);
    }
}

// From src/ThirdParty_Scaleform/0x0095D190_FUN_0095D190.cpp
// FUNCTION: 0x0095D190
void Object::FUN_0095D190(float a, float b, int c, int d, int e) {
    unkC = a; unk10 = b; unk0 = c; unk4 = d; unk8 = e; embedded.FUN_0095CEE0(0);
}

// From src/ThirdParty_Scaleform/0x0095D1C0_FUN_0095D1C0.cpp
// FUNCTION: 0x0095D1C0
void Container::FUN_0095D1C0(const void* source) {
    int count = this->count + 1;
    FUN_009478A0(count);
    data[count - 1].FUN_009CEDB0(source);
}

// From src/ThirdParty_Scaleform/0x0095D1F0_FUN_0095D1F0.cpp
// FUNCTION: 0x0095D1F0
Obj* __fastcall FUN_0095D1F0(Obj* self) {
    int* p = &self->unk14;
    for (int i=0; i<3; ++i) p[i]=0;
    self->unk20=0;
    self->FUN_0095D190(0.0f, 0.0f, 0, 0, 0);
    return self;
}

// From src/ThirdParty_Scaleform/0x0095DDA0_FUN_0095DDA0.cpp
// FUNCTION: 0x0095DDA0
void ResourceRef::Assign(const RefInput& other)
{
    vtable = *other.base;
    RefPayload* source = other.payload;
    if (source->count == 0 && source->object != 0)
        source->object->AddRef();
    if (unk4 == 0 && unk8 != 0)
        unk8->Release();
    unk4 = source->count;
    unk8 = (GFxResource*)source->object;
}

// From src/ThirdParty_Scaleform/0x0095DDF0_FUN_0095DDF0.cpp
// FUNCTION: 0x0095DDF0
unsigned Reader::GetByte(unsigned index) const {
    unsigned i1 = index + 1;
    unsigned i2 = index + 2;
    unsigned i3 = index + 3;
    unsigned result = object->pages[i3 >> 12][i3 & 0xfff];
    result = (result << 8) | object->pages[i2 >> 12][i2 & 0xfff];
    result = (result << 8) | object->pages[i1 >> 12][i1 & 0xfff];
    result = (result << 8) | object->pages[index >> 12][index & 0xfff];
    return result;
}

// From src/ThirdParty_Scaleform/0x0095DE70_FUN_0095DE70.cpp
// FUNCTION: 0x0095DE70
unsigned PagedByteReader::Read(unsigned idx, int* out)
{
    int v = (signed char)dir->pages[idx >> 12][idx & 0xfff];
    if (!(v & 1))
    {
        *out = v >> 1;
        return 1;
    }
    unsigned n = idx + 1;
    *out = ((int)(signed char)dir->pages[n >> 12][n & 0xfff] << 7) | ((v >> 1) & 0x7f);
    return 2;
}

// From src/ThirdParty_Scaleform/0x0095E070_FUN_0095E070.cpp
// FUNCTION: 0x0095E070
int __fastcall FUN_0095E070(Buffer** self, void*, unsigned offset, unsigned* result) {
    const Buffer& bytes = **self;
    unsigned char first = bytes[offset];
    switch (first & 3) {
    case 0:
        *result = first >> 2;
        return 1;
    case 1:
        *result = (bytes[offset + 1] << 6) | (first >> 2);
        return 2;
    case 2: {
        unsigned upper = (bytes[offset + 2] << 8) | bytes[offset + 1];
        *result = (upper << 6) | (first >> 2);
        return 3;
    }
    default: {
        unsigned upper = (bytes[offset + 3] << 16) | (bytes[offset + 2] << 8) | bytes[offset + 1];
        *result = (upper << 6) | (first >> 2);
        return 4;
    }
    }
}

// From src/ThirdParty_Scaleform/0x0095E230_FUN_0095E230.cpp
// FUNCTION: 0x0095E230
unsigned __fastcall FUN_0095E230(unsigned char**** self, void*, unsigned pos, unsigned char* out)
{
    Byte* begin = out;
    *begin++ = (*self)[3][pos >> 12][pos & 0xfff];
    unsigned count = DAT_00B4CC8C[begin[-1] & 15];
    unsigned remaining = count;
    ++pos;
    ++out;
    while (remaining > 0) {
        *out++ = (*self)[3][pos >> 12][pos & 0xfff];
        ++pos;
        --remaining;
    }
    return count + 1;
}

// From src/ThirdParty_Scaleform/0x0095E300_FUN_0095E300.cpp
// FUNCTION: 0x0095E300
ResourceHandle& ResourceHandle::operator=(const ResourceHandle& other) {
    target = other.target;
    if (*reinterpret_cast<const int*>(&other.weak) == 0 && reinterpret_cast<GFxResource* const*>(&other)[2] != 0)
        ((GFxResource*)reinterpret_cast<GFxResource* const*>(&other)[2])->AddRef();
    if (*reinterpret_cast<const int*>(&weak) == 0 && reinterpret_cast<GFxResource**>(this)[2] != 0)
        reinterpret_cast<GFxResource**>(this)[2]->Release();
    *reinterpret_cast<int*>(&weak) = *reinterpret_cast<const int*>(&other.weak);
    reinterpret_cast<GFxResource**>(this)[2] = reinterpret_cast<GFxResource* const*>(&other)[2];
    return *this;
}

// From src/ThirdParty_Scaleform/0x0095E7D0_FUN_0095E7D0.cpp
// FUNCTION: 0x0095E7D0
unsigned short __fastcall FUN_0095E7D0(void* self, void*, int value) {
    void* object = *(void**)((char*)self + 0xc);
    int index = ((FindFn)(*(void***)object)[3])(object, value);
    if (index != -1) {
        struct { float x, y, z, w; } result;
        object = *(void**)((char*)self + 0xc);
        ((GetFn)(*(void***)object)[12])(object, index, &result);
        return (unsigned short)-result.y;
    }
    return 0;
}
