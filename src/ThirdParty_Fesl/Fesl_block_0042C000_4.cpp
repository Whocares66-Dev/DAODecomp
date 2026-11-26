#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class FeslBuf { public: char pad[0x18]; unsigned unk18; void Reset(); };
class FeslObject : public FeslBuf { public: void FUN_00424690(const char*, const char*); void FUN_00424580(const char*, unsigned); void FUN_00427C70(FeslObject*, const char*, unsigned, unsigned, int, int); void FUN_0042C7B0(FeslObject*, const char*, struct Event*, unsigned*, unsigned); };
struct Event { unsigned lo, hi; char type[64]; unsigned time; char pad[4]; };
extern const char* DAT_00BF1964;
// Serializes events and their attributes into a Fesl object.

// Sets a tag and named values on a Fesl object.
struct DaoObj {
    char pad0[0x18];
    int tag18;
    char pad1[0xc];
    int val28;
    void FUN_0041FE20();
    void FUN_00424580(const char* key, int value);
};

struct FeslTxn
{
    int pad0[6];
    int unk18;
    void Init();
    void SetTxn(const char*, int);
};
struct FeslWrapper
{
    void Build(FeslTxn*, int, int, int, int, int, int, int, int, int, int, int, int);
    void Forward(FeslTxn*, int, int, int, int, int, int, int, int, int, int, int, int);
};
extern int DAT_00BF15D4;

class ServiceHubImpl { public: void Idle(); };
namespace ResultType { typedef struct { virtual void f0(); virtual int f1(); } Type; }
namespace InterfaceType { typedef struct { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual ResultType::Type* f5(); } Type; }
extern ServiceHubImpl* DAT_00C1D9E4;
extern bool DAT_00C1D9FE;
extern InterfaceType::Type* DAT_00C1DA08;
extern void* DAT_00C1DA20;
void __fastcall FUN_004323C0(void*);
namespace DirtySDK { void NetConnIdle(); }
// Runs the service hub and network idle processing.

extern struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void Free(void*, int);
} *DAT_00C1D9E0;
struct Holder {
    void* begin;
    void* end;
    int unk8, unkC;
    void* inlineBuf;
    void __thiscall Destroy(void* a, void* b);
    void FUN_0042ED10();
};
// Destroys the range and frees the buffer unless it is the inline one.

struct FeslRecord { int data[23]; };
struct FeslArray { FeslRecord* first; FeslRecord* last; FeslRecord* end; void FUN_0042E7F0(FeslRecord*, FeslRecord*); void FUN_004215A0(void*, int); };
void* __stdcall FUN_0042A2D0(unsigned);
FeslRecord** FUN_00425BC0(FeslRecord**, FeslRecord*, FeslRecord*, FeslRecord*, FeslRecord*);


// Inserts a 92-byte record into the array, growing it when necessary.

struct Pair8 {
    unsigned key;
    void* value;
};

struct InsertResult {
    void* node;
    void** bucket;
    bool inserted;
};

struct BoolTag {
    bool value;
};

struct FeslHashEntry {
    int pad[2];
    unsigned key;
};

struct FeslHashTable {
    InsertResult FUN_0042E620(const Pair8* pair, BoolTag tag);
};

struct FeslHashOwner {
    int unk00;
    FeslHashTable table;
    void FUN_0042EFB0(unsigned key, FeslHashEntry* entry);
};

// Inserts a key/entry pair into the hash table at +0x4 and records the key at entry+0x8.

extern "C" int __cdecl printf(const char*, ...);
struct FeslData { int unk0, unk4, unk8, unkC; char unk10; void* unk14; int unk18; short unk1C; };
extern void* PTR_FUN_00ae19d0;
extern unsigned char FUN_004208C0(FeslData*, int);
extern void FUN_0042F070(FeslData*, int);
struct FeslCallback { virtual void f0(); virtual void f1(); virtual void f2(); virtual int f3(FeslData*); };
struct FeslAllocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(int, int); };
extern FeslAllocator* DAT_00c1d9e0;
// Builds a request, passes it to the callback, and releases its allocation.

struct FUN_004258F0 {
    int unk0[5];
    FUN_004258F0(int);
};

struct FESLBuffer {
    int unk0[5];
    FESLBuffer(int*);
};

// The common polymorphic member type at +0xe4 and +0xf8.
struct Part {
    virtual void f();
    int unk4;
    short unk8;
    short padA;
    Part() : unk4(0), unk8(0) {}
};

struct Array {
    int *unk0, *unk4, *unk8;
    int unkC;
    int *unk10;
    int data[160];
    Array() {
        int* p = data;
        unk10 = p;
        unk4 = p;
        unk0 = p;
        p += 160;
        unk8 = p;
    }
};

struct ListHead {
    int *unk0, *unk4;
    int unk8, unkC;
};

__forceinline int* Prepare(ListHead* head, int* count, int* buffer) {
    memset(head, 0, sizeof(*head));
    *count = 0;
    return buffer;
}

// Address-based stand-in: the executable supplies no class name.
struct Fesl_0042FE80 {
    virtual void FUN_0042FFB0();
    int unk4;
    char unk8[64];
    char unk48;
    char pad49[31];
    int unk68;
    char unk6C[76];
    int unkB8[9];
    int unkDC, unkE0;
    Part unkE4;
    int unkF0, unkF4;
    Part unkF8;
    Array unk104;
    int unk398;
    ListHead unk39C;
    int unk3AC;
    FESLBuffer unk3B0;
    char unk3C4[0x39c];
    int unk760;
    Fesl_0042FE80();
};

// Initializes the embedded buffers, circular list head, and state fields.

// From src/ThirdParty_Fesl/0x0042C7B0_FUN_0042C7B0.cpp
// FUNCTION: 0x0042C7B0
void FeslObject::FUN_0042C7B0(FeslObject* obj, const char* session, Event* events, unsigned* attributes, unsigned count) {
 int storage[16], valueStorage[8], attrStorage[8];
 char* buf = (char*)storage; char* value = (char*)valueStorage; char* attr = (char*)attrStorage;
 const char* txn = DAT_00BF1964;
 obj->Reset(); obj->unk18 = 0x6773756d;
 obj->FUN_00424690("TXN", txn);
 obj->FUN_00424690("sessionId", session);
 obj->FUN_00424580("events.[]", count);
 unsigned i = 0;
 if (i < count) {
 unsigned* t = &events->time;
 do {
  sprintf(buf, "events.%d.userId", i);
  sprintf(value, "%I64d", t[-18], t[-17]);
  obj->FUN_00424690(buf, value);
  sprintf(buf, "events.%d.eventType", i);
  obj->FUN_00424690(buf, (char*)(t - 16));
  sprintf(buf, "events.%d.eventTime", i);
  obj->FUN_00424580(buf, *t);
  sprintf(attr, "events.%d.attributes", i);
  FUN_00427C70(obj, attr, attributes[i*2+1], attributes[i*2], 0, 0);
  ++i; t += 20;
 } while (i < count);
 }
}

// From src/ThirdParty_Fesl/0x0042E000_FUN_0042E000.cpp
// FUNCTION: 0x0042E000
void __stdcall FUN_0042E000(DaoObj* object, int lid, int gid, int pid, char keep)
{
    object->FUN_0041FE20();
    object->tag18 = 0x48584652;
    object->val28 = 3;
    object->FUN_00424580("LID", lid);
    object->FUN_00424580("GID", gid);
    object->FUN_00424580("PID", pid);
    object->FUN_00424580("HKEEP", keep != 0);
}

// From src/ThirdParty_Fesl/0x0042E950_FUN_0042E950.cpp
// FUNCTION: 0x0042E950
void FeslWrapper::Build(FeslTxn* txn, int a1, int a2, int a3, int a4, int a5,
                       int a6, int a7, int a8, int a9, int a10, int a11, int a12)
{
    int value = DAT_00BF15D4;
    txn->Init();
    txn->unk18 = 0x61636374;
    txn->SetTxn("TXN", value);
    Forward(txn, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12);
}

// From src/ThirdParty_Fesl/0x0042EBD0_FUN_0042EBD0.cpp
// FUNCTION: 0x0042EBD0
void FUN_0042EBD0() {
    ServiceHubImpl* hub = DAT_00C1D9E4;
    DAT_00C1D9FE = true;
    if (DAT_00C1DA20) FUN_004323C0(DAT_00C1DA20);
    else {
        if (!hub) { DAT_00C1D9FE = false; return; }
        if (!(DAT_00C1DA08->f5()->f1() & 2)) DirtySDK::NetConnIdle();
    }
    if (hub) hub->Idle();
    DAT_00C1D9FE = false;
}

// From src/ThirdParty_Fesl/0x0042ED10_FUN_0042ED10.cpp
// FUNCTION: 0x0042ED10
void Holder::FUN_0042ED10()
{
    Destroy(begin, end);
    void* p = begin;
    if (p && p != inlineBuf) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0) DAT_00C1D9E0->Free(p, 0);
        else free(p);
    }
}

// From src/ThirdParty_Fesl/0x0042EE30_FUN_0042EE30.cpp
// FUNCTION: 0x0042EE30
void __fastcall FUN_0042EE30(FeslArray* self, void*, FeslRecord* pos, FeslRecord* value) {
    FeslRecord* last = self->last;

    if (last != self->end) {
        FeslRecord* source = value;
        FeslRecord* insertion = pos;
        if (source >= insertion && source < last) ++source;
        if (last) *last = *(last - 1);
        FeslRecord* q = self->last;
        FeslRecord* p = q - 1;
        while (p != insertion) { --p; --q; *q = *p; }
        *insertion = *source;
        ++self->last;
    } else {
        int count = last - self->first;
        int capacity = count ? count * 2 : 1;
        FeslRecord* allocation = (FeslRecord*)FUN_0042A2D0(capacity);
        FeslRecord* inserted;
        FeslRecord* first = self->first;
        FUN_00425BC0(&inserted, first, (FeslRecord* volatile&)pos, allocation, pos);
        FeslRecord* output = inserted;
        if (output) *output = *value;
        FeslRecord* next = output + 1;
        FeslRecord* suffixEnd = self->last;
        FUN_00425BC0(&pos, pos, suffixEnd, next, (FeslRecord* volatile&)pos);
        self->FUN_0042E7F0(self->first, self->last);
        self->FUN_004215A0(self->first, self->end - self->first);
        self->first = allocation;
        self->end = allocation + capacity;
        self->last = pos;
    }
}

// From src/ThirdParty_Fesl/0x0042EFB0_FUN_0042EFB0.cpp
// FUNCTION: 0x0042EFB0
void FeslHashOwner::FUN_0042EFB0(unsigned key, FeslHashEntry* entry) {
    Pair8 pair;
    pair.key = key;
    pair.value = entry;
    BoolTag tag;
    tag.value = false;
    table.FUN_0042E620(&pair, tag);
    entry->key = key;
}

// From src/ThirdParty_Fesl/0x0042F420_FUN_0042F420.cpp
// FUNCTION: 0x0042F420
int FUN_0042F420(int a, int b, FeslCallback* callback) {
    FeslData data;
    data.unk0 = 0; data.unk4 = 0; data.unk8 = 0; data.unkC = 0;
    data.unk10 = 0; data.unk14 = &PTR_FUN_00ae19d0; data.unk18 = 0; data.unk1C = 0;
    unsigned char allocated = FUN_004208C0(&data, a);
    FUN_0042F070(&data, b);
    int result = callback->f3(&data);
    if (allocated) {
        if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
        DAT_00c1d9e0->f8(data.unk8, 2);
    }
    return result;
}

// From src/ThirdParty_Fesl/0x0042FE80_FUN_0042FE80.cpp
// FUNCTION: 0x0042FE80
Fesl_0042FE80::Fesl_0042FE80()
    : unk3B0(Prepare(&unk39C, &unk3AC,
                    (int*)&FUN_004258F0((int)unk3C4))) {
    unk39C.unk0 = (int*)&unk39C;
    unk39C.unk4 = (int*)&unk39C;
    unk39C.unk8 = 0;
    *(char*)&unk39C.unkC = 0;
    unk3AC = 0;
    memset(unk8, 0, 64);
    memset(unk6C, 0, 76);
    memset(unkB8, 0, sizeof(unkB8));
    unk48 = 0;
    unkE0 = 0;
    unkF4 = 0;
    unkDC = 0;
    unkF0 = 0;
    unk4 = 0;
    unk68 = 0;
    unk760 = 0;
}
