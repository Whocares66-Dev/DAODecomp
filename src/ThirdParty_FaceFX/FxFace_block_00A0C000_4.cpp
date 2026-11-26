#include <intrin.h>
#include <string.h>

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

struct FxName { int a, b; ~FxName(); };
namespace OC3Ent { namespace Face { void FxFree(void*, int); } }

namespace OC3Ent { namespace Face {
struct FxNameEntry { int value; };
struct FxName { unsigned entry; static unsigned NullName; };
} }
struct FxItem { OC3Ent::Face::FxName name; };
struct FxTable { FxItem** items; int unk4; unsigned count; };
extern FxTable* DAT_00C4BD60;
__forceinline OC3Ent::Face::FxNameEntry* getName(OC3Ent::Face::FxName* a) {
if (a->entry) return (OC3Ent::Face::FxNameEntry*)a->entry;
a->entry = OC3Ent::Face::FxName::NullName; return (OC3Ent::Face::FxNameEntry*)a->entry;
}
__forceinline bool equalName(OC3Ent::Face::FxName* a, OC3Ent::Face::FxName* b) { if (a->entry) return ((OC3Ent::Face::FxNameEntry*)a->entry)->value == ((OC3Ent::Face::FxNameEntry*)b->entry)->value;
return getName(a)->value == ((OC3Ent::Face::FxNameEntry*)b->entry)->value; }
// Finds an item whose name matches, substituting the null name when unset.

class GASObject {
public:
    virtual bool vfunction4(const void*);
};

struct FUN_00A0DE30 {
    int unk00, unk04, unk08; unsigned char unk0C;
    int unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    float unk30; int unk34, unk38; float unk3C, unk40;
    FUN_00A0DE30(int a, int b, int c);
};

// Sets a float at +0x30 and an int at +0x2C, only while the int at +4 is 0 or 1.

struct FaceFXStandIn_00A0DE80 {
    int unk0;
    int unk4;
    char pad8[0x24];
    int unk2C;
    float unk30;
    void FUN_00A0DE80(int a, float b);
};

namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }
void* __cdecl memcpy(void*, const void*, unsigned int);
class FaceString {
public:
    char* data;
    unsigned int size;
    FaceString* FUN_00A0DEA0(const char* text);
};
// Allocates and copies a null-terminated string.

struct FxStream {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10(void*, int);
    virtual void unk14(void*, int);
};
struct FxArchive {
    FxStream* unk0;
    int unk4;
    int unk8;
    bool unkC;
};
__forceinline bool saving(FxArchive* a) { return a->unk4 == 4 || a->unk4 == 2 || a->unk4 == 3; }
__forceinline void write(FxArchive* a, void* item) {
 if (a->unk8 == 1) a->unk0->unk14(item, 1);
 else a->unk0->unk14(item, 1);
}
// Processes a byte through the stream selected by the archive mode.

__forceinline bool IsWriting(int m) {bool r = false; if (m == 4 || m == 2 || m == 3) r = true; return r;}
typedef void (__thiscall *Method)(void*, void*, int);
// Transfers four bytes through the stream, reversing their order when required.

struct IndexData {
    int* values;
    int unk4;
    unsigned count;
};
struct FaceFxArray {
    char pad0[0x28];
    IndexData* data;
    int FUN_00A0E200(unsigned index);
};

struct FXTable {
    char pad[0x18];
    char *rows;
};

class FXHolder {
public:
    char pad[0x28];
    FXTable *table;
    unsigned int GetRowValue(int index);
};

// From src/ThirdParty_FaceFX/0x00A0CA90_FUN_00A0CA90.cpp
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

// From src/ThirdParty_FaceFX/0x00A0CCF0_FUN_00A0CCF0.cpp
// FUNCTION: 0x00A0CCF0
void __fastcall FUN_00A0CCF0(FxName** param_1)
{
    FxName* p = param_1[0];
    FxName* end = p + reinterpret_cast<int*>(param_1)[2];
    while (p != end) {
        if (p != 0)
            p->~FxName();
        ++p;
    }
    OC3Ent::Face::FxFree(param_1[0], reinterpret_cast<int*>(param_1)[1] * 8);
    param_1[0] = 0;
    reinterpret_cast<int*>(param_1)[2] = 0;
    reinterpret_cast<int*>(param_1)[1] = 0;
}

// From src/ThirdParty_FaceFX/0x00A0DBC0_FUN_00A0DBC0.cpp
// FUNCTION: 0x00A0DBC0
FxItem* FUN_00A0DBC0(OC3Ent::Face::FxName* name)
{
    if (DAT_00C4BD60) {
        unsigned count = DAT_00C4BD60->count;
        for (unsigned i = 0; i < count; ++i) {
            if (equalName(&DAT_00C4BD60->items[i]->name, name))
                return DAT_00C4BD60->items[i];
        }
    }
    return 0;
}

// From src/ThirdParty_FaceFX/0x00A0DC30_FUN_00A0DC30.cpp
// FUNCTION: 0x00A0DC30
bool GASObject::vfunction4(const void* p2)
{
    return this == p2;
}

// From src/ThirdParty_FaceFX/0x00A0DE30_FUN_00A0DE30.cpp
// FUNCTION: 0x00A0DE30
FUN_00A0DE30::FUN_00A0DE30(int a, int b, int c) {
    unk30 = 0.0f; unk3C = 0.0f; unk00 = a; unk40 = 0.0f;
    unk04 = b; unk08 = c; unk0C = 0; unk10 = 0; unk14 = 0;
    unk18 = 0; unk1C = 0; unk20 = 0; unk24 = 0; unk2C = 0; unk34 = 0;
}

// From src/ThirdParty_FaceFX/0x00A0DE80_FUN_00A0DE80.cpp
// FUNCTION: 0x00A0DE80
void FaceFXStandIn_00A0DE80::FUN_00A0DE80(int a, float b) {
    if (unk4 == 0 || unk4 == 1) {
        unk2C = a;
        unk30 = b;
    }
}

// From src/ThirdParty_FaceFX/0x00A0DEA0_FUN_00A0DEA0.cpp
// FUNCTION: 0x00A0DEA0
FaceString* FaceString::FUN_00A0DEA0(const char* text) {
    unsigned int count = strlen(text);
    size = count + 1;
    data = (char*)OC3Ent::Face::FxAlloc(count + 1);
    memcpy(data, text, count);
    data[count] = 0;
    return this;
}

// From src/ThirdParty_FaceFX/0x00A0DEF0_FUN_00A0DEF0.cpp
// FUNCTION: 0x00A0DEF0
FxArchive* __cdecl FUN_00A0DEF0(FxArchive* archive, void* item) {
 if (archive->unkC) {
  if (saving(archive)) write(archive, item);
  else archive->unk0->unk10(item, 1);
 }
 return archive;
}

// From src/ThirdParty_FaceFX/0x00A0E0F0_FUN_00A0E0F0.cpp
// FUNCTION: 0x00A0E0F0
void* FUN_00A0E0F0(int* stream, float* value)
{
    if (*((char*)stream + 12)) {
        if (IsWriting(stream[1])) {
            if (stream[2] == 1) {
                float temp = *value;
                unsigned i = 0, j = 3;
                do {
                    ((char*)&temp)[i] ^= ((char*)&temp)[j];
                    ((char*)&temp)[j] ^= ((char*)&temp)[i];
                    ((char*)&temp)[i] ^= ((char*)&temp)[j];
                    ++i; --j;
                } while (i < j);
                (*(Method**)*stream)[5]((void*)*stream, &temp, 4);
            } else (*(Method**)*stream)[5]((void*)*stream, value, 4);
        } else {
            (*(Method**)*stream)[4]((void*)*stream, value, 4);
            if (stream[2] == 1) {
                unsigned i = 0, j = 3;
                do {
                    ((char*)value)[i] ^= ((char*)value)[j];
                    ((char*)value)[j] ^= ((char*)value)[i];
                    ((char*)value)[i] ^= ((char*)value)[j];
                    ++i; --j;
                } while (i < j);
            }
        }
    }
    return stream;
}

// From src/ThirdParty_FaceFX/0x00A0E200_FUN_00A0E200.cpp
// FUNCTION: 0x00A0E200
int FaceFxArray::FUN_00A0E200(unsigned index) {
    if (index != 0xffffffff && index < data->count)
        return data->values[index];
    return 0;
}

// From src/ThirdParty_FaceFX/0x00A0E250_FUN_00A0E250.cpp
// FUNCTION: 0x00A0E250
unsigned int FXHolder::GetRowValue(int index)
{
    return *(unsigned int *)(table->rows + (index << 4) + 0xc);
}
