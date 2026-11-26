#include "GFxMeshSet.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)

struct ScaleformState; struct PointArray; struct Source;
struct Obj { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual float f15(); void FUN_009489C0(GFxMeshSet*, PointArray*, int*, ScaleformState*); };
struct Owner_0095BB00 { char pad[0x20]; char flag; char tail[3]; void FUN_0095BB00(PointArray*); };
struct ScaleformSettings00947160 { int a[3]; unsigned count1; int b; void** ptr1; int c[2]; unsigned count2; int d; void** ptr2; int rest[8]; unsigned char saved; void FUN_009D5810(float); };
ScaleformSettings00947160* __fastcall FUN_00947160(ScaleformSettings00947160*);
void __fastcall FUN_009D5830(void*);

struct ScaleformState { char pad[0x168]; int source[2]; void FUN_009D43F0(); void FUN_009D4D50(); float* FUN_009D4EB0(float*, float*); };
void __fastcall FUN_009D3710(GFxMeshSet*, void*, int*);
void __fastcall FUN_009D0B40(GFxMeshSet*, void*, float*, float);
struct GFxMorphCharacterDef { char pad[0x10]; Obj obj; float bounds[4]; char pad24[0x18]; unsigned char flags; char pad3d[0x93]; Owner_0095BB00* entries; unsigned count; void FUN_0095CF80(GFxMeshSet*, float, int*, ScaleformState*); };
// Builds mesh geometry from the morph character's paths.

extern const unsigned char DAT_00B4CC8C[];

struct FUN_0095E070_Data {
    struct ByteArray {
        unsigned unk0, unk4;
        const unsigned char* unk8;
        __forceinline const unsigned char& operator[](unsigned pos) const {
            return unk8[pos];
        }
    };
    const ByteArray* buffer;
    unsigned FUN_0095E2B0(unsigned pos, unsigned char* out) const;
};

// Copies one packed glyph edge and returns its byte length.

struct ChunkedData {
    int pad0[3];
    unsigned char** pages;
};

struct Decoder {
    int pad0[4];
    ChunkedData* data;
    int pad14;
    int offset;

    float FUN_0095ECE0(int index);
};

// Reads a signed 16-bit value from paged data and converts it to an unsigned float.

template<class T>
struct GPodVector {
    unsigned size;
    unsigned unk04;
    T* data;

    __forceinline const T& operator[](unsigned index) const {
        return data[index];
    }
};

template<class Buffer>
struct GFxCompactedFont {
    int pad0[4];
    const Buffer* buffer;
    int count;
    unsigned tableOffset;

    int FUN_0095EE90(unsigned short key) const;
};

// Finds the glyph index by binary-searching eight-byte records for the character code.

class PagedByteReader
{
public:
    char pad0[4]; unsigned unk04;
    unsigned short unk08, unk0A, unk0C, unk0E;
    unsigned Read(unsigned idx, int* out);
    void FUN_0095F1A0(unsigned idx);
};
// Reads four packed values into consecutive 16-bit fields.

struct FUN_0095F310_Data {
    int pad0[2];
    short a, b, c, d;
    void Convert(float* out);
};

// Converts four signed 16-bit coordinates to floats.

struct ResourceData {
    char pad[16];
    int unk10;
    GFxResource* unk14;
    float unk18, unk1C, unk20, unk24, unk28, unk2C;
};
// Copies a resource reference and its associated float values.

// From src/ThirdParty_Scaleform/0x0095CF80_FUN_0095CF80.cpp
// FUNCTION: 0x0095CF80
void GFxMorphCharacterDef::FUN_0095CF80(GFxMeshSet* mesh, float value, int* param, ScaleformState* state) {
 float temp[4]; ScaleformSettings00947160 settings;
 FUN_00947160(&settings); settings.FUN_009D5810(value);
 settings.saved = (flags >> 3) & 1;
 if(flags & 0x10) ((void (__thiscall*)(GFxMeshSet*, float*, float))FUN_009D0B40)(mesh,bounds, obj.f15());
 if(state) { state->FUN_009D43F0(); if(flags & 0x10) ((void (__thiscall*)(GFxMeshSet*, float*, float))FUN_009D0B40)(mesh,state->FUN_009D4EB0(temp,bounds), obj.f15()); }
 unsigned& n=*(unsigned*)&value;
 if(count > 0) { unsigned off=0; n=count; do { Owner_0095BB00* entry=(Owner_0095BB00*)((char*)entries+off); if(((Owner_0095BB00*)((char*)entries+off))->flag) { obj.FUN_009489C0(mesh,(PointArray*)&settings,param,state); FUN_009D5830(&settings); } else entry->FUN_0095BB00((PointArray*)&settings); off+=0x24; } while(--n); }
 obj.FUN_009489C0(mesh,(PointArray*)&settings,param,state);
 if(state && state->source[1]) { state->FUN_009D4D50(); ((void (__thiscall*)(GFxMeshSet*, int*))FUN_009D3710)(mesh,state->source); }
 if(settings.count2) { void** p=settings.ptr2+settings.count2-1; do { --settings.count2; if(*p) GMemory::Free(*p); --p; } while(settings.count2); settings.count2=-1; if(settings.ptr2) GMemory::Free(settings.ptr2); }
 if(settings.count1) { void** p=settings.ptr1+settings.count1-1; do { --settings.count1; if(*p) GMemory::Free(*p); --p; } while(settings.count1); settings.count1=-1; if(settings.ptr1) GMemory::Free(settings.ptr1); }
}

// From src/ThirdParty_Scaleform/0x0095E2B0_FUN_0095E2B0.cpp
// FUNCTION: 0x0095E2B0
unsigned FUN_0095E070_Data::FUN_0095E2B0(unsigned pos, unsigned char* out) const {
    unsigned char* begin = out;
    *begin++ = (*buffer)[pos];
    unsigned count = DAT_00B4CC8C[begin[-1] & 15];
    ++pos;
    ++out;
    for (unsigned i = 0; i < count; ++i) {
        *out++ = (*buffer)[pos++];
    }
    return count + 1;
}

// From src/ThirdParty_Scaleform/0x0095ECE0_FUN_0095ECE0.cpp
// FUNCTION: 0x0095ECE0
float Decoder::FUN_0095ECE0(int index) {
    unsigned int pos = offset + index * 8 + 2;
    unsigned int next = pos + 1;
    unsigned char** pages = data->pages;

    unsigned char high = pages[next >> 12][next & 0xfff];
    unsigned char low = pages[pos >> 12][pos & 0xfff];
    short value = (short)((high << 8) | low);
    unsigned int unsignedValue = (unsigned int)(int)value;
    return (float)unsignedValue;
}

// From src/ThirdParty_Scaleform/0x0095EE90_FUN_0095EE90.cpp
// FUNCTION: 0x0095EE90
template<> int GFxCompactedFont<GPodVector<unsigned char> >::FUN_0095EE90(unsigned short key) const
{
    int high = count - 1;
    int low = 0;
    if (high >= 0) {
        unsigned table = tableOffset;
        do {
            int mid = (high + low) / 2;
            unsigned offset = table + mid * 8;
            unsigned value = ((*buffer)[offset + 1] << 8) | (*buffer)[offset];
            if (key == value)
                return mid;
            if (key < value)
                high = mid - 1;
            else
                low = mid + 1;
        } while (low <= high);
    }
    return -1;
}

// From src/ThirdParty_Scaleform/0x0095F1A0_FUN_0095F1A0.cpp
// FUNCTION: 0x0095F1A0
void PagedByteReader::FUN_0095F1A0(unsigned idx)
{
    int value;
    unk04 = idx;
    idx += Read(idx, &value);
    unk04 = idx;
    unk08 = (unsigned short)value;
    idx += Read(idx, &value);
    unk04 = idx;
    unk0A = (unsigned short)value;
    idx += Read(idx, &value);
    unk04 = idx;
    unk0C = (unsigned short)value;
    idx += Read(idx, &value);
    unk04 = idx;
    unk0E = (unsigned short)value;
}

// From src/ThirdParty_Scaleform/0x0095F310_FUN_0095F310.cpp
// FUNCTION: 0x0095F310
void FUN_0095F310_Data::Convert(float* out) {
    float values[4];
    values[0] = (float)a;
    values[1] = (float)b;
    values[2] = (float)c;
    values[3] = (float)d;
    out[0] = values[0];
    out[1] = values[1];
    out[2] = values[2];
    out[3] = values[3];
}

// From src/ThirdParty_Scaleform/0x0095FF70_FUN_0095FF70.cpp
// FUNCTION: 0x0095FF70
ResourceData* __fastcall FUN_0095FF70(ResourceData* self, void*, const ResourceData* other) {
    if (!other->unk10 && other->unk14) reinterpret_cast<GFxResource*>(other->unk14)->AddRef();
    if (!self->unk10 && self->unk14) self->unk14->Release();
    self->unk10 = other->unk10;
    self->unk14 = other->unk14;
    float a = other->unk1C, b = other->unk20, c = other->unk24;
    self->unk18 = other->unk18;
    self->unk1C = a; self->unk20 = b; self->unk24 = c;
    float d = other->unk2C;
    self->unk28 = other->unk28; self->unk2C = d;
    return self;
}
