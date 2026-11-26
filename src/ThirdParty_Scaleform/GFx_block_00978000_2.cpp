#include <string.h>

namespace GMemory { void __stdcall Free(void*); }
struct GFxArrayData {
    void* data;
    unsigned size, capacity;
    void __fastcall FUN_00979560(void*, unsigned);
    void __fastcall FUN_009796E0(void*, unsigned);
};
// Resizes the allocation when its requested size leaves the permitted range.

struct Obj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual bool Match(unsigned a);
};
struct Entry {
    unsigned next;
    unsigned key;
    Obj* obj;
    unsigned extra;
    unsigned pad;
};
struct Table {
    unsigned count;
    unsigned mask;
    Entry entries[1];
};
struct Key { unsigned key; unsigned arg; };

struct Holder {
    Table* t;
    // Looks up a key in a chained hash table, returns entry index or -1.
    int FUN_009798A0(const Key* k, unsigned idx) const;
};

struct Value12 { unsigned a, b; void* c; };
struct FUN_00979F00_Class { void FUN_00979F00(const Value12&); char pad[0x50]; };
struct PageTable { unsigned count, capacity, unk8; void*** pages; void FUN_009F1100(unsigned); __forceinline void append(void* c) { unsigned index = count >> 6; if (index >= capacity) FUN_009F1100(index); pages[index][count & 63] = c; ++count; } };
struct FUN_0097A0B0_Class {
 unsigned width, height; char pad[0xc]; FUN_00979F00_Class list; PageTable table;
 void FUN_0097A0B0(unsigned, unsigned, void*);
};
// Inserts a value into the bounded collection or the overflow page table.

class GFxFontResource;

struct GlyphEntry {
    GFxFontResource* font;
    char pad4[0x24];
};

struct GlyphArray {
    GlyphEntry* data;
    unsigned size;
    __forceinline const GlyphEntry& operator[](unsigned index) const {
        return data[index];
    }
};

struct PackingConfig {
    char pad0[0x24];
    bool separateFonts;
};

// The caller at 0x0097ACF0 constructs this 356-byte object on the stack.
struct Buffer356 {
    PackingConfig* config;
    int FUN_0097A2C0(GlyphArray* glyphs, unsigned begin, unsigned end, int textureCount);
    int FUN_0097A630(GlyphArray* volatile input);
};

__forceinline int ProcessRange(Buffer356* packer, GlyphArray* glyphs,
                               unsigned begin, unsigned end, int textureCount)
{
    return packer->FUN_0097A2C0(glyphs, begin, end, textureCount);
}

// Packs glyphs together or in consecutive runs by font and returns the texture count.

struct VecLike {
    unsigned a, b, c, d;
    float x, y, z, w, q, r;
    VecLike& FUN_00979600(const VecLike& other);
};
struct Owner {
    VecLike* data;
    int count;
    void FUN_009796E0(int size);
    void FUN_0097A6B0(const VecLike& value);
};
// Copies a value into the next slot after growing the backing array.

struct LookupOwner
{
    unsigned int* table;
    int FUN_009798A0(unsigned int* key, unsigned int mask);
    int* FUN_0097A850(unsigned int* key);
};

// Checks the table, hashes the key, and returns the matching entry payload.

struct FUN_0097AFA0This
{
    int pad0[35];
    unsigned short unk8C;
    void FUN_0097AFA0(bool enabled);
};

// Sets or clears bit 0x10 in the word at +0x8c.

struct ScaleformObject {
    int pad0[35];
    unsigned short flags;
    void SetFlag(char enabled);
};

struct GFxCharacterData {
    char pad0[0x78];
    char* unk78;
};
class GFxCharacter {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual GFxCharacterData* vf58();
    char* FUN_0097B030();
};
// Returns the field at offset 0x78 of the virtual result, advanced by 0x10.

struct GMatrix2D { void Prepend(const GMatrix2D&); };
typedef struct { int pad[9]; void* parent; int pad2[8]; float matrix[6]; void FUN_0097B040(GMatrix2D*); } AnonymousThis;

struct Unknown {
    char pad0[0x24];
    Unknown* child;
    float matrix[8];
    void FUN_0097B100(Unknown* out);
    void Update(float* p);
};

// From src/ThirdParty_Scaleform/0x009796E0_FUN_009796E0.cpp
// FUNCTION: 0x009796E0
void __fastcall GFxArrayData::FUN_009796E0(void*, unsigned count)
{
    unsigned flags = ((volatile GFxArrayData*)this)->capacity;
    unsigned cap = flags & 0x3fffffff;
    size = count;
    if (!count) {
        unsigned mode = flags >> 30;
        if (!mode || ((((unsigned char)(mode >> 1) & 1) == 0) || cap <= count) && !(mode & 1)) {
            capacity = flags & 0xc0000000;
            if (data) GMemory::Free(data);
            data = 0;
        }
    } else if (count > cap || count <= (cap >>= 1)) {
        FUN_00979560((void*)cap, count + (count >> 2));
    }
}

// From src/ThirdParty_Scaleform/0x009798A0_FUN_009798A0.cpp
// FUNCTION: 0x009798A0
int Holder::FUN_009798A0(const Key* k, unsigned idx) const
{
    const Entry* e = &t->entries[idx];
    unsigned i = idx;
    if (e->next != 0xFFFFFFFE && ((((e->key >> 6) ^ e->extra) ^ e->key) & t->mask) == idx) {
        for (;;) {
            if (((((e->key >> 6) ^ e->extra) ^ e->key) & t->mask) == idx && e->key == k->key) {
                if (e->obj->Match(k->arg))
                    return i;
            }
            i = e->next;
            if (i == 0xFFFFFFFF)
                break;
            e = &t->entries[i];
        }
    }
    return -1;
}

// From src/ThirdParty_Scaleform/0x0097A0B0_FUN_0097A0B0.cpp
// FUNCTION: 0x0097A0B0
void FUN_0097A0B0_Class::FUN_0097A0B0(unsigned a, unsigned b, void* c) {
 if (a && b && a <= width && b <= height) {
  Value12 value = {a,b,c};
  list.FUN_00979F00(value);
 } else {
  table.append(c);
 }
}

// From src/ThirdParty_Scaleform/0x0097A630_FUN_0097A630.cpp
// FUNCTION: 0x0097A630
int Buffer356::FUN_0097A630(GlyphArray* volatile input)
{
    int count = 0;
    if (config->separateFonts) {
        GlyphArray* glyphs = input;
        unsigned begin = 0;
        unsigned i = 1;
        if (i < glyphs->size) {
            do {
                if ((*glyphs)[i - 1].font != (*glyphs)[i].font) {
                    count = FUN_0097A2C0(glyphs, begin, i, count);
                    begin = i;
                }
                ++i;
            } while (i < glyphs->size);
        }
        unsigned end = glyphs->size;
        return ProcessRange(this, glyphs, begin, end, count);
    } else {
        GlyphArray* glyphs = input;
        return ProcessRange(this, glyphs, 0, glyphs->size, 0);
    }
}

// From src/ThirdParty_Scaleform/0x0097A6B0_FUN_0097A6B0.cpp
// FUNCTION: 0x0097A6B0
void Owner::FUN_0097A6B0(const VecLike& value)
{
    int index = count + 1;
    FUN_009796E0(index);
    data[index - 1].FUN_00979600(value);
}

// From src/ThirdParty_Scaleform/0x0097A850_FUN_0097A850.cpp
// FUNCTION: 0x0097A850
int* LookupOwner::FUN_0097A850(unsigned int* key)
{
    if (table != 0)
    {
        unsigned int hash = ((*key >> 6) ^ key[2] ^ *key) & table[1];
        int index = FUN_009798A0(key, hash);
        if (index >= 0)
        {
            int* result = (int*)table + index * 5 + 3;
            if (result != 0)
                return result + 3;
        }
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0097AFA0_FUN_0097AFA0.cpp
// FUNCTION: 0x0097AFA0
void FUN_0097AFA0This::FUN_0097AFA0(bool enabled)
{
    if (enabled) {
        unk8C |= 0x10;
        return;
    }

    unk8C &= 0xffef;
}

// From src/ThirdParty_Scaleform/0x0097AFC0_FUN_0097AFC0.cpp
// FUNCTION: 0x0097AFC0
void ScaleformObject::SetFlag(char enabled)
{
    if (enabled != 0) {
        flags |= 0x60;
        return;
    }
    flags = (flags & 0xffdf) | 0x40;
}

// From src/ThirdParty_Scaleform/0x0097B030_FUN_0097B030.cpp
// FUNCTION: 0x0097B030
char* GFxCharacter::FUN_0097B030() {
    return vf58()->unk78 + 0x10;
}

// From src/ThirdParty_Scaleform/0x0097B040_FUN_0097B040.cpp
// FUNCTION: 0x0097B040
void AnonymousThis::FUN_0097B040(GMatrix2D* out) {
    if (parent) {
        ((AnonymousThis*)parent)->FUN_0097B040(out);
        out->Prepend(*reinterpret_cast<GMatrix2D*>(matrix));
        return;
    }
    float* dst = reinterpret_cast<float*>(out);
    dst[0] = matrix[0]; dst[1] = matrix[1]; dst[2] = matrix[2];
    dst[3] = matrix[3]; dst[4] = matrix[4]; dst[5] = matrix[5];
}

// From src/ThirdParty_Scaleform/0x0097B100_FUN_0097B100.cpp
// FUNCTION: 0x0097B100
void Unknown::FUN_0097B100(Unknown* out)
{
    if (child) {
        child->FUN_0097B100(out);
        out->Update(matrix);
    } else {
        memcpy(out, matrix, 0x20);
    }
}
