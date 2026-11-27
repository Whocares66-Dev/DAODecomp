#include <stdlib.h>
#include <stdio.h>

struct Entry { int pad[2]; int key; Entry* next; };
struct Query { int pad[6]; int key; };
extern Entry* DAT_00BF13B0;

struct FeslObject {
    void FUN_0041FE20();
    void FUN_00424580(const char*, int);
    int pad0[6];
    int unk18;
    int pad1[3];
    int unk28;
};

extern "C" int __cdecl printf(const char*, ...);
struct Allocator {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6();
    virtual void* alloc(unsigned, int);
};
struct Context;
struct Object { Object* FUN_00428A90(Context*); };
struct Context { char pad[0xd4]; Object* unkD4; };
extern Allocator* DAT_00C1D9E0;
extern Context* DAT_00C1D9E4;
static __forceinline Object* Make(Context* context) {
    void* p;
    if (DAT_00C1D9E0) p = DAT_00C1D9E0->alloc(0x1c, 0);
    else p = malloc(0x1c);
    if (p) return ((Object*)p)->FUN_00428A90(context);
    return 0;
}
// Allocates and initializes the object held at offset 0xd4.

class FeslBuf { public: char pad[0x18]; int unk18; void Reset(); void FUN_00424580(const char*, unsigned); void FUN_00424690(const char*, const char*); };
extern const char* DAT_00BF14A8;
// Builds an account request with credentials and a MAC address.

extern char* DAT_00BF14D8;

// Stand-in for the object: a stored tag at +0x18 and two methods it calls.
struct FeslTxnObj {
    char pad0[0x18];
    unsigned int tag;
    void FUN_0041FE20();
    void FUN_00424690(const char* name, char* value);
};

// Starts a "TXN" transaction on the object: stamps the tag and calls the initializer.

struct FUN_0042AA60_Object {
    int pad0[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};

extern char* DAT_00BF152C;

extern char* DAT_00BF1580;
typedef struct {
    int unk0[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
    void FUN_004247C0(const char*, int, int);
} FeslRequest;
// Initializes a request with ticket, machine and optional terms version fields.

struct Unnamed {
    char pad0[0x18];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, int);
};
extern const char* DAT_00BF15B0;
// Initializes a request with screen-name search parameters.

struct FUN_0042B330_Object {
    void FUN_0041FE20();
    void FUN_00424690(const char*, int);
};
extern char* DAT_00BF15BC;

struct Target { void FUN_00424630(char* text, int a, int b); };
extern const char DAT_00AE1A84[];
struct FeslThing {
    int pad0[2];
    int pad08[16];
    Target* target;
    void FUN_0042B920(const char* a, int b, int c);
};

struct FeslField {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Read(char *, int);
    int unk4, unk8;
};
struct FeslRecord { int unk0; FeslField unk4; FeslField unk10; };
struct FeslContext { void FUN_00424690(const char *, const char *); };
// Reads two fields and forwards their text to the context.

// From src/ThirdParty_Fesl/0x00428B60_FUN_00428B60.cpp
// FUNCTION: 0x00428B60
Entry* __stdcall FUN_00428B60(Query* query)
{
    int key = query->key;
    if (key == -1)
        return 0;
    Entry** link = &DAT_00BF13B0;
    Entry* item = DAT_00BF13B0;
    while (item != 0) {
        if (item->key == key)
            return *link;
        ++link;
        item = *link;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00429350_FUN_00429350.cpp
// FUNCTION: 0x00429350
void __stdcall FUN_00429350(FeslObject* self, int a, int b, int c) {
    self->FUN_0041FE20();
    self->unk18 = 0x504c5654;
    self->unk28 = 3;
    self->FUN_00424580("LID", a);
    self->FUN_00424580("GID", b);
    self->FUN_00424580("PID", c);
}

// From src/ThirdParty_Fesl/0x00429660_FUN_00429660.cpp
// FUNCTION: 0x00429660
void __stdcall FUN_00429660(FeslObject* self, int a, int b, int c) {
    self->FUN_0041FE20();
    self->unk18 = 0x44514547;
    self->unk28 = 3;
    self->FUN_00424580("LID", a);
    self->FUN_00424580("GID", b);
    self->FUN_00424580("PID", c);
}

// From src/ThirdParty_Fesl/0x00429B90_FUN_00429B90.cpp
// FUNCTION: 0x00429B90
void FUN_00429B90() {
    Context* context = DAT_00C1D9E4;
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    DAT_00C1D9E4->unkD4 = Make(context);
}

// From src/ThirdParty_Fesl/0x0042B920_FUN_0042B920.cpp
// FUNCTION: 0x0042B920
void FeslThing::FUN_0042B920(const char* a, int b, int c)
{
    int buffer[32];
    _snprintf((char*)buffer, 0x80, DAT_00AE1A84, (char*)this + 0x28, a, (char*)this + 8);
    target->FUN_00424630((char*)buffer, b, c);
}

// From src/ThirdParty_Fesl/0x0042BA50_FUN_0042BA50.cpp
// FUNCTION: 0x0042BA50
void __stdcall FUN_0042BA50(FeslContext *context, FeslRecord *record, const char *a, const char *b) {
    int storage[7];
    char *buf = (char*)storage;
    buf[0] = 0;
    record->unk4.Read(buf, 25);
    context->FUN_00424690(a, buf);
    buf[0] = 0;
    record->unk10.Read(buf, 25);
    context->FUN_00424690(b, buf);
}
