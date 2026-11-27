#include "gfx/GMemory.h"
#include <string.h>

class TextRef { public: int value; bool FUN_0091F920(const char*); };

#pragma pack(push, 4)
class GASValue;
class Value { public: unsigned char type, unk1, unk2, unk3; double number; void FUN_00983360(); void FUN_00983480(const GASValue&); };
class GASValue { public: unsigned char type, unk1, unk2, unk3; double number; int extra; GASValue(int*); void FUN_00983ED0(const GASValue*); };
#pragma pack(pop)

class FUN_0091F9D0_type { public: void Set(double); };

void FUN_009BF800();

void FUN_009BFA00();

void FUN_009BF500();

class GASObject { public: int pad[16]; bool vfunction7(char*, TextRef*, GASValue*); };

class GASMouseCtorFunction : public GASObject { public: GASValue field40; bool FUN_009BFB40(char*, TextRef*, GASValue*); };

struct Entry { int* ptr; int unk4; };

class ArrayData { public: Entry* data; unsigned unk4, unk8; void FUN_00924580(unsigned); };

struct RefNode { int pad0[3]; int refCount; void FUN_009802B0(); };

struct Holder { int pad0[3]; RefNode* node; };

struct Arg4 { Holder* FUN_0097DC20(); };

struct Target { int pad[13]; void FUN_009C0300(int a, int b, int c, RefNode** p, int d, int e); };

struct Sec { void Call(int a, int b, int c, Arg4* d); };

#define TGT (reinterpret_cast<Target*>(reinterpret_cast<char*>(this) - 0x34))

// From src/ThirdParty_Scaleform/0x009BFB40_FUN_009BFB40.cpp
// FUNCTION: 0x009BFB40
bool GASMouseCtorFunction::FUN_009BFB40(char* context, TextRef* name, GASValue* result)
{
    char* data = *(char**)(context+0x78);
    if (data[0x294] == 1) {
        int key = name->value;
        if (key == *(int*)(data+0x1f4)) { result->FUN_00983ED0(&field40); return true; }
        if (key == *(int*)(data+0x1f8)) {
            if (result->type >= 5) ((Value*)result)->FUN_00983360();
            result->number = 1.0; result->type = 3;
            return GASObject::vfunction7(context, name, result);
        }
        if (key == *(int*)(data+0x1fc)) {
            if (result->type >= 5) ((Value*)result)->FUN_00983360();
            result->number = 2.0; result->type = 3;
            return GASObject::vfunction7(context, name, result);
        }
        if (key == *(int*)(data+0x200)) ((FUN_0091F9D0_type*)result)->Set(3.0);
        else if (key == *(int*)(data+0x204)) ((FUN_0091F9D0_type*)result)->Set(0.0);
        else if (key == *(int*)(data+0x208)) ((FUN_0091F9D0_type*)result)->Set(1.0);
        else if (key == *(int*)(data+0x20c)) ((FUN_0091F9D0_type*)result)->Set(2.0);
        else if (name->FUN_0091F920("getTopMostEntity")) {
            int temp[4]; ((Value*)result)->FUN_00983480(((GASValue*)temp)->GASValue::GASValue((int*)FUN_009BF800)); if (((Value*)temp)->type >= 5) ((Value*)temp)->FUN_00983360(); return true;
        } else if (name->FUN_0091F920("getPosition")) {
            int temp[4]; ((Value*)result)->FUN_00983480(((GASValue*)temp)->GASValue::GASValue((int*)FUN_009BFA00)); if (((Value*)temp)->type >= 5) ((Value*)temp)->FUN_00983360(); return true;
        } else if (name->FUN_0091F920("getButtonsState")) {
            int temp[4]; ((Value*)result)->FUN_00983480(((GASValue*)temp)->GASValue::GASValue((int*)FUN_009BF500)); if (((Value*)temp)->type >= 5) ((Value*)temp)->FUN_00983360(); return true;
        }
    }
    return GASObject::vfunction7(context, name, result);
}

// From src/ThirdParty_Scaleform/0x009BFDF0_FUN_009BFDF0.cpp
// FUNCTION: 0x009BFDF0
void __fastcall FUN_009BFDF0(int* p)
{
    int i = p[15] - 1;
    if (i >= 0) {
        ArrayData* data = (ArrayData*)(p + 14);
        do {
            Entry* __restrict entry = &data->data[i];
            if (entry->unk4) {
                int* obj = entry->ptr;
                if (!*(char*)(obj + 1)) {
                    if (entry->ptr && --*entry->ptr == 0) GMemory::Free(entry->ptr);
                    entry->ptr = 0;
                    entry->unk4 = 0;
                }
            }
            if (!entry->unk4) {
                if (p[18] == 1) {
                    unsigned n = p[19];
                    p[18] = 0;
                    unsigned flags = n >> 30;
                    if (flags) {
                        if ((unsigned char)(flags >> 1) & 1) {
                            if (0 < (n & 0x3fffffff)) goto skipfree;
                        }
                        if (flags & 1) goto skipfree;
                    }
                    p[19] = n & 0xc0000000;
                    if (p[17]) GMemory::Free((void*)p[17]);
                    p[17] = 0;
                } else {
                    void* dest = (void*)(p[17] + i * 4);
                    memmove(dest, (char*)dest + 4, (p[18] - i) * 4 - 4);
                    --p[18];
                }
            skipfree:
                if (data->unk4 == 1) data->FUN_00924580(0);
                else {
                    Entry* __restrict removed = &data->data[i];
                    int* obj = removed->ptr;
                    if (obj && --*obj == 0) GMemory::Free(obj);
                    memmove(data->data + i, data->data + i + 1, (data->unk4 - i) * 8 - 8);
                    --data->unk4;
                }
            }
        } while (--i >= 0);
    }
}

// Forwards a call to FUN_009C0300 with constant 0x5d, wrapping the argument's node in a ref pointer.
// FUNCTION: 0x009C06C0
void Sec::Call(int a, int b, int c, Arg4* d)
{
    if (d) {
        RefNode* r = d->FUN_0097DC20()->node;
        r->refCount++;
        RefNode* tmp = r;
        TGT->FUN_009C0300(a, b, 0x5d, &tmp, c, 0);
        if (--r->refCount == 0)
            r->FUN_009802B0();
    } else {
        TGT->FUN_009C0300(a, b, 0x5d, 0, c, 0);
    }
}
