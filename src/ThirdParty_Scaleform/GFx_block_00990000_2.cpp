#include <string.h>
#include <windows.h>

void FUN_00991630(void* a, int b, int c, int d);
void FUN_009916E0(int* first, int field, int second, int third);

struct Target {
    void FUN_009884F0(void* value);
};
struct Wrapper {
    int pad0[4];
    Target* wrapped;
    void* FUN_00990E20(void* param_1);
};
// Forwards a value to the wrapped object at +0x10 and returns it.

typedef struct {
    void FUN_0098C2B0();
    void FUN_009907E0(const char*, int, int*, unsigned char, char, int);
} Data;
typedef struct {
    virtual void vfunction0();
    virtual void vfunction1(int);
    char pad4[12];
    Data* unk10;
    char pad14[0x139];
    unsigned char unk14D;
    void FUN_00990E60(const char*, int, char, int*, int);
} Object;

// Updates the text and notifies the object.

namespace GMemory { void __stdcall Free(void* ptr); }
struct RefBlock { int unk0; int unk4; LONG unk8; };
struct RefHolder { int unk0; RefBlock* unk4; };
// Decrements the referenced block's count and frees it when it reaches zero.

float FUN_00915B20(float);
struct DataC4 { char pad[0x26]; unsigned short unk26; };
struct DataCC { char pad[0x10]; float unk10; };
struct Data0 { char pad[0x14a]; unsigned short unk14A; char pad14c[2]; unsigned char unk14E; };
struct Context { Data0* unk0; char pad[0xc0]; DataC4* unkC4; char padC8[4]; DataCC* unkCC; };
// Computes a scaled value from the context's two optional multipliers.

struct Entry { unsigned short text[22]; unsigned char length; char pad[3]; };
struct Array { Entry* data; };
struct Key { const unsigned short* text; int length; };
class FUN_00990A10_Class { public: int FUN_00990A10(const unsigned short*, int, const unsigned short*, volatile int); };
// Searches sorted entries for a key and returns its position.

struct UnknownObject {
    char pad0[0x44];
    float unk44;
    char pad48[4];
    float unk4C;
    char pad50[0xb8];
    unsigned unk108;
    char pad10C[0x41];
    unsigned char unk14D;
};
int FUN_00990C10(int);
bool __fastcall FUN_009913E0(UnknownObject*);
// Computes a nonnegative remaining value from the object's timing fields.

struct ObjectView;

struct ObjectListener {
    virtual void v0();
    virtual void v1();
    virtual void OnChanged(ObjectView* view, unsigned value);
};

struct DwordField {
    void SetDword_0x28(int value);
};

struct ObjectView {
    char pad0[0x18];
    ObjectListener* listener;
    char pad1c[0x2c - 0x1c];
    DwordField field2c;
    char pad30[0x54 - 0x30];
    unsigned count;
    unsigned FUN_00991880();
    bool FUN_00991C00(unsigned value);
};

// Clamps a count to the allowed maximum, stores it and notifies the listener.

struct Fields {
 volatile int unk0, unk4, unk8, unkC; volatile float unk10; int unk14, unk18, unk1C, unk20, unk24, unk28; volatile int unk2C; int unk30, unk34, unk38, unk3C; volatile float unk40, unk44, unk48; int unk4C[8]; int unk6C, unk70; volatile short unk74; int unk78, unk7C, unk80, unk84, unk88, unk8C, unk90, unk94, unk98, unk9C; volatile float unkA0; volatile char unkA4, unkA5; int unkA8;
};
struct Embedded { void FUN_00987890(int, int); };
// Initializes a Scaleform object and its embedded data.

// From src/ThirdParty_Scaleform/0x00990E20_FUN_00990E20.cpp
// FUNCTION: 0x00990E20
void* Wrapper::FUN_00990E20(void* param_1) {
    wrapped->FUN_009884F0(param_1);
    return param_1;
}

// From src/ThirdParty_Scaleform/0x00990E60_FUN_00990E60.cpp
// FUNCTION: 0x00990E60
void Object::FUN_00990E60(const char* text, int length, char flag, int* arg, int last)
{
    unk10->FUN_0098C2B0();
    if (length == -1)
        length = strlen(text);
    unk10->FUN_009907E0(text, length, arg, (unk14D >> 2) & 1, flag, last);
    vfunction1(0x106);
}

// From src/ThirdParty_Scaleform/0x00991160_FUN_00991160.cpp
// FUNCTION: 0x00991160
void __fastcall FUN_00991160(RefHolder* self) {
    RefBlock* block = self->unk4;
    if (InterlockedExchangeAdd(&block->unk8, -1) - 1 == 0)
        GMemory::Free(block);
}

// From src/ThirdParty_Scaleform/0x00991330_FUN_00991330.cpp
// FUNCTION: 0x00991330
float __fastcall FUN_00991330(Context* p) {
    unsigned storage;
    float& result = reinterpret_cast<float&>(storage);
    result = FUN_00915B20((float)p->unkC4->unk26);
    if (p->unkCC->unk10 != 1.0f) result *= p->unkCC->unk10;
    if (p->unk0->unk14E & 4) result *= FUN_00915B20((float)p->unk0->unk14A);
    return result;
}

// From src/ThirdParty_Scaleform/0x00991630_FUN_00991630.cpp
// FUNCTION: 0x00991630
int FUN_00991630(Array* array, int count, Key* key, FUN_00990A10_Class* compare)
{
    int lo = 0;
    int hi = count - 1;
    if (hi > 0) {
        do {
            if (hi == -1) break;
            int mid = (hi + lo) / 2;
            Entry* entry = &array->data[mid];
            int result = -compare->FUN_00990A10(key->text, key->length, entry->text, entry->length);
            if (result == 0) return mid;
            if (result < 0) lo = mid + 1;
            else hi = mid - 1;
        } while (lo < hi);
    }
    if (lo <= hi) {
        int length = key->length;
        const unsigned short* text = key->text;
        Entry* entry = &array->data[lo];
        do {
            if (-compare->FUN_00990A10(text, length, entry->text, entry->length) >= 0) return lo;
            ++lo;
            ++entry;
        } while (lo <= hi);
    }
    return lo;
}

// From src/ThirdParty_Scaleform/0x009917C0_FUN_009917C0.cpp
// FUNCTION: 0x009917C0
unsigned __fastcall FUN_009917C0(UnknownObject* self) {
    if (self->unk14D & 8) return 0;
    int adjustment;
    if (!FUN_009913E0(self)) adjustment = FUN_00990C10(60);
    else adjustment = 0;
    float zero = 0.0f;
    float base = self->unk108 > 0 ? (float)self->unk108 : zero;
    float delta = self->unk4C - self->unk44;
    float value = base - delta + adjustment;
    float result = value < zero ? zero : value; value = result;
    return (unsigned)value;
}

// From src/ThirdParty_Scaleform/0x00991AE0_FUN_00991AE0.cpp
// FUNCTION: 0x00991AE0
void FUN_00991AE0(void* param_1, int param_2, int param_3)
{
    FUN_00991630(param_1, *(int*)((char*)param_1 + 4), param_2, param_3);
}

// From src/ThirdParty_Scaleform/0x00991B00_FUN_00991B00.cpp
// FUNCTION: 0x00991B00
void FUN_00991B00(int* first, int second, int third)
{
    FUN_009916E0(first, first[1], second, third);
}

// From src/ThirdParty_Scaleform/0x00991C00_FUN_00991C00.cpp
// FUNCTION: 0x00991C00
bool ObjectView::FUN_00991C00(unsigned value)
{
    bool changed = false;
    unsigned max = FUN_00991880();
    if (value > max)
        value = max;
    if (count != value) {
        field2c.SetDword_0x28(value);
        ObjectListener* l = listener;
        if (l)
            l->OnChanged(this, value);
        changed = true;
    }
    return changed;
}

// From src/ThirdParty_Scaleform/0x009921C0_FUN_009921C0.cpp
// FUNCTION: 0x009921C0
Fields* __fastcall FUN_009921C0(Fields* p, int, int a, int b) {
 p->unk0=0; p->unk4=0; p->unk10=0.0; p->unk8=0; p->unkC=0; p->unk14=0; p->unk18=0; p->unk1C=0; p->unk40=0.0; p->unk2C=a; p->unk44=0.0; p->unk48=0.0;
 p->unk20=-1; p->unk24=0; p->unk28=0; p->unk30=b; p->unk34=0; p->unk38=0; p->unk3C=0;
 ((Embedded*)&p->unk4C)->FUN_00987890(b,0);
 p->unk6C=0; p->unk70=0; p->unk74=0; p->unk78=0; p->unk7C=0; p->unk80=0; p->unk84=0; p->unk88=0; p->unk8C=0; p->unk90=0; p->unk94=0; p->unkA0=1.0; p->unk98=0; p->unk9C=0; p->unkA4=0; p->unkA5=0; p->unkA8=0; return p;
}
