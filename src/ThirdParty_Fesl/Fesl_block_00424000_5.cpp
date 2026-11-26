#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

extern "C" int printf(const char*, ...);
struct FeslAllocator {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* Alloc(int size, int flags);
};
extern FeslAllocator* DAT_00C1D9E0;
struct FeslObjBase {
    virtual void f0();
    int unk04, unk08;
    FeslObjBase() : unk04(0), unk08(0) {}
};
struct FeslObj : FeslObjBase { virtual void f0(); };
struct FeslContext {
    void FUN_0041F4A0(FeslObj*);
    void FUN_004243B0();
};
static __forceinline void* FeslAlloc(int n) {
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0) return DAT_00C1D9E0->Alloc(n, 0);
    return malloc(n);
}
inline void* operator new(size_t, void* p) { return p; }
// Allocates and initializes an object before passing it to the receiving object.

struct FeslObject2 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual unsigned f12(); };
struct FeslObject1 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual FeslObject2* f5(); };
extern FeslObject1* DAT_00C1DA08;
struct Node { unsigned unk0; int unk4; Node* next; };
struct FeslBlockList { int pad0[3]; unsigned unkC; unsigned unk10; int unk14; int pad18[2]; int unk20; int pad24[3]; int unk30; Node* unk34; int unk38; void FUN_0041FA20(size_t); unsigned FUN_0041F9C0(unsigned, unsigned); };
struct FeslObject : FeslBlockList { int FUN_004244D0(unsigned, unsigned); void FUN_004247C0(char*, unsigned char*, int); };

void __fastcall FUN_0041FB30(int*);
namespace DirtySDK { int TagFieldSetBinary(unsigned, unsigned, unsigned, unsigned char*, int); }
// Writes binary data to a tag field, growing the block as needed.

class TagFieldOwner { public: const char* FUN_0041FC40(const char* key); };
class FeslFields {
public:
    int pad0[2];
    char unk08[32];
    char unk28[32];
    TagFieldOwner* unk48;
    float FUN_00425E50(const char* key, float fallback);
};
// Formats a key, looks up its value, and converts it to a float.

struct FeslConfig {
    void FUN_00424580(const char* name, unsigned int count);
    void FUN_00424690(const char* name, const char* value);
};

// Writes "<name>.[]" = count, then "<name>.<i>" = values[i] for each element.

extern char* DAT_00BF161C;
extern const char DAT_00AE31D8[];
extern const char DAT_00AE3810[];
extern const char DAT_00AE3600[];
struct Request {
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, char*);
    void FUN_00424580(const char*, int);
};
struct TransactionOwner {
    void FUN_00425F90(Request*, int, unsigned, const char*);
    void FUN_00426020(Request*, int, unsigned, int);
};
// Forwards transaction metadata into a request and its owner.

extern char* DAT_00BF1628;
extern const char DAT_00AE31D8[];
extern const char DAT_00AE3600[];
extern const char DAT_00AE3810[];

struct Object {
    void FUN_0041FE20();
    void FUN_00424690(const char*, char*);
    void FUN_00425F90(Object*, int, unsigned, const char*);
    void FUN_00424580(const char*, int);
    void FUN_00426080(Object*, int, unsigned, int);
};

struct Txn {
    int pad[6];
    int signature;
    void Init();
    void AddTxn(const char*, char*);
    void AddChunk(const char*, int);
};

struct Builder {
    void FUN_00425F90(Txn*, int, unsigned, const char*);
    void FUN_004260E0(Txn*, int, unsigned, const char*);
};

extern char* DAT_00BF1634;

namespace DirtySDK { void __cdecl ProtoAriesClose(void*); }
typedef struct {
    virtual void f0();
    virtual void f1();
    virtual void f2();
} Callback;
typedef struct {
    int unk0;
    Callback* unk4;
    void* unk8;
    int unkC;
    int unk10;
    int unk14;
    char unk18;
} State;
// Clears connection state and closes the Aries connection.

class FeslTimer
{
public:
    char pad0[0x10];
    int unk10;
    char pad14[5];
    unsigned char unk19;
    void SetTimeout(int timeout);
};

struct FUN_00426AE0Class {
    int pad0[2];
    void* unk8;
    int pad0C[3];
    unsigned char unk18;
    int Send(int* packet);
};
namespace DirtySDK { int ProtoAriesSend(void* self, int a, int b, int c, int d); }

struct FeslTxn {
    char pad[0x18];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, void*);
};
extern void* DAT_00BF1760;
extern const char DAT_00AE31D8[];
// Forwards transaction chunk setup and labels it TXN.

extern char* DAT_00BF176C;

struct FeslTxnObj {
    char pad0[0x18];
    unsigned int tag;
    void FUN_0041FE20();
    void FUN_00424690(const char* name, char* value);
};

// Starts a transaction object with the "knhc" tag and TXN name.

// From src/ThirdParty_Fesl/0x004243B0_FUN_004243B0.cpp
// FUNCTION: 0x004243B0
void FeslContext::FUN_004243B0() {
    void* mem = FeslAlloc(12);
    FUN_0041F4A0(mem ? new (mem) FeslObj : 0);
}

// From src/ThirdParty_Fesl/0x004247C0_FUN_004247C0.cpp
// FUNCTION: 0x004247C0
void FeslObject::FUN_004247C0(char* name, unsigned char* bytes, int count) {
 if (!unk30 && unk38) {
  int result = DirtySDK::TagFieldSetBinary(unkC, unk10, (unsigned)name, bytes, count);
  if (result < 0) { unk20 = -100; return; }
  unk14 = result; return;
 }
 unsigned size = strlen(name) + count + 32;
 int offset = FUN_004244D0(size, (unsigned)name);
 int result = DirtySDK::TagFieldSetBinary(unkC, unk10, (unsigned)name, bytes, count);
 if (result < 0) {
  unsigned blocksize = FUN_0041F9C0(offset, size);
  while (result < 0) {
   FUN_0041FA20(blocksize);
   result = DirtySDK::TagFieldSetBinary(unkC, unk10, (unsigned)name, bytes, count);
   if (result < 0) {
   FUN_0041FB30((int*)this);
   blocksize += DAT_00C1DA08->f5()->f12();
   }
  }
 }
 unk14 += result - unk34->unk4;
 unk34->unk4 = result;
}

// From src/ThirdParty_Fesl/0x00425E50_FUN_00425E50.cpp
// FUNCTION: 0x00425E50
float FeslFields::FUN_00425E50(const char* key, float fallback) {
    int storage[32];
    char* buffer = (char*)storage;
    _snprintf(buffer, 128, "%s%s%s", unk28, key, unk08);
    TagFieldOwner* owner = unk48;
    const char* value = owner->FUN_0041FC40(buffer);
    if (value) return (float)atof(value);
    volatile float result = fallback;
    return result;
}

// From src/ThirdParty_Fesl/0x00425F90_FUN_00425F90.cpp
// FUNCTION: 0x00425F90
void __stdcall FUN_00425F90(FeslConfig* cfg, const char** values, unsigned int count, const char* name)
{
    int key[16];
    int idx[16];
    sprintf((char*)key, "%s.[]", name);
    cfg->FUN_00424580((char*)key, count);
    for (unsigned int i = 0; i < count; i++) {
        sprintf((char*)idx, "%s.%d", name, i);
        cfg->FUN_00424690((char*)idx, values[i]);
    }
}

// From src/ThirdParty_Fesl/0x00426020_FUN_00426020.cpp
// FUNCTION: 0x00426020
void TransactionOwner::FUN_00426020(Request* request, int a, unsigned b, int chunkSize) {
    char* value = DAT_00BF161C;
    request->FUN_0041FE20();
    request->unk18 = 0x61636869;
    request->FUN_00424690(DAT_00AE31D8, value);
    FUN_00425F90(request, a, b, DAT_00AE3810);
    request->FUN_00424580(DAT_00AE3600, chunkSize);
}

// From src/ThirdParty_Fesl/0x00426080_FUN_00426080.cpp
// FUNCTION: 0x00426080
void Object::FUN_00426080(Object* param_1, int param_2, unsigned param_3, int param_4) {
    char* p = DAT_00BF1628;
    param_1->FUN_0041FE20();
    *(int*)((char*)param_1 + 0x18) = 0x61636869;
    param_1->FUN_00424690(DAT_00AE31D8, p);
    FUN_00425F90(param_1, param_2, param_3, DAT_00AE3810);
    param_1->FUN_00424580(DAT_00AE3600, param_4);
}

// From src/ThirdParty_Fesl/0x004260E0_FUN_004260E0.cpp
// FUNCTION: 0x004260E0
void Builder::FUN_004260E0(Txn* txn, int arg2, unsigned arg3, const char* arg4) {
    char* global = DAT_00BF1634;
    txn->Init();
    txn->signature = 0x61636869;
    txn->AddTxn("TXN", global);
    this->FUN_00425F90(txn, arg2, arg3, "names");
    txn->AddChunk("chunkSize", (int)arg4);
}

// From src/ThirdParty_Fesl/0x00426A80_FUN_00426A80.cpp
// FUNCTION: 0x00426A80
void __fastcall FUN_00426A80(State* state) {
    state->unkC = 0;
    state->unk14 = 0;
    if (state->unk18) {
        state->unk18 = 0;
        state->unk4->f2();
    }
    DirtySDK::ProtoAriesClose(state->unk8);
}

// From src/ThirdParty_Fesl/0x00426AB0_FUN_00426AB0.cpp
// FUNCTION: 0x00426AB0
void FeslTimer::SetTimeout(int timeout)
{
    unk19 = 1;
    unk10 = 0x3A980;
    if ((unsigned int)timeout > 0)
        unk10 = timeout;
}

// From src/ThirdParty_Fesl/0x00426AE0_FUN_00426AE0.cpp
// FUNCTION: 0x00426AE0
int FUN_00426AE0Class::Send(int* packet) {
    if (!unk18) return -205;
    return DirtySDK::ProtoAriesSend(unk8, packet[0], packet[1], packet[2], packet[3]);
}

// From src/ThirdParty_Fesl/0x00426F00_FUN_00426F00.cpp
// FUNCTION: 0x00426F00
void __stdcall FUN_00426F00(FeslTxn* txn) {
    void* chunks = DAT_00BF1760;
    txn->FUN_0041FE20();
    txn->unk18 = 0x63686e6b;
    txn->FUN_00424690(DAT_00AE31D8, chunks);
}

// From src/ThirdParty_Fesl/0x00426F30_FUN_00426F30.cpp
// FUNCTION: 0x00426F30
void __stdcall FUN_00426F30(FeslTxnObj* param_1)
{
    char* value = DAT_00BF176C;
    param_1->FUN_0041FE20();
    param_1->tag = 0x63686e6b;
    param_1->FUN_00424690("TXN", value);
}
