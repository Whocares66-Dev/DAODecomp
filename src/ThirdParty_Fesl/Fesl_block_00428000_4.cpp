#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <new>
#include <intrin.h>
#include <string.h>

typedef struct { void FUN_00424690(const char*, const char*); void FUN_00424580(const char*, unsigned); } FeslContext;

struct Entry { char unk0[64]; unsigned unk40; };
// Writes indexed keys and rank orders and their counts.

class FeslRequest {
public:
    int pad0[6];
    unsigned unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, int);
};

extern const char* DAT_00BF1AFC;

// Stand-in owner: the function receives its `this` in ecx (edi), and both callees are called with it.
class FeslHost {
public:
    void FUN_00428640(FeslRequest* request, const char* key, int ownerType, int minRank, int maxRank, unsigned periodId, int periodPast, int rankOrder);
    void FUN_00428530(FeslRequest* request, const char** values, unsigned count);
    void FUN_004287A0(FeslRequest* request, const char* key, int ownerType, int minRank, int maxRank, unsigned periodId, int periodPast, const char** values, unsigned count, int rankOrder);
};

// Writes the TXN header to the request, then the ranking keys and the indexed values.

extern struct {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void* allocate(size_t, int);
} *DAT_00C1D9E0;

struct FeslBaseA {
    virtual void a0() = 0;
};
struct FeslBaseB {
    int unk8;
    FeslBaseB(int p) : unk8(p) {}
    virtual void b0() = 0;
};
struct FeslObj : FeslBaseA, FeslBaseB {
    FeslObj(int p) : FeslBaseB(p) { FUN_004231C0(); }
    virtual void a0();
    virtual void b0();
    void FUN_004231C0() throw();
};

// Allocates and initializes a 12-byte FESL object.

struct TelemApi;
namespace DirtySDK { TelemApi* TelemApiCreate(int, int); }
struct FeslRegistry;
struct FeslObject { void FUN_004362B0(int); FeslObject* FUN_00428A90(FeslRegistry*); };
struct FeslManager {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual FeslObject* f14();
};
struct FeslConfig {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual int f28();
};
extern FeslManager* DAT_00C1DA08;
extern FeslObject* DAT_00C1DA20;
extern int DAT_00AE199C, DAT_00AE1A8C, DAT_00AE1C14, DAT_00AE1C48, DAT_00AE1C50;
struct FeslRegistry { int pad[2]; void* entries[16]; };
// Initializes telemetry and registers its interfaces.

extern const char DAT_00AE32B8[];
extern const char DAT_00AE32BC[];
struct FeslThing {
    void FUN_0041FE20();
    void FUN_00424580(const char* key, int value);
    int pad0[6];
    int unk18;
    int unk1C[3];
    int unk28;
};

struct FeslPacket { void FUN_00424580(const char*, int); };
typedef void (__thiscall *VirtualCall)(void*, FeslPacket*, int,int,int,int,int,int,int,int);
// Forwards arguments to a virtual function and records the LID and GID.

struct FeslMessage {
    int pad0[6]; int unk18; int pad1C[3]; int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char*, int);
};

struct FeslMsg {
    char pad0[0x18];
    int unk18;
    char pad1[0x28 - 0x1c];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char* key, int value);
    void FUN_00424690(const char* key, const char* value);
};

// Builds a request message with LID/GID/ALLOWED/PID and, if not allowed, REASON.

class FeslBuf {
public:
 char pad0[0x18];
 int unk18;
 char pad1c[0xc];
 int unk28;
 void Reset();
 void FUN_00424580(const char*, int);
 void FUN_00424690(const char*, const char*);
};
struct FeslPair { const char* name; const char* value; };
// Initializes a Fesl buffer and adds named parameters.

// Source class names are unrecovered. The outer type uses the constructor address;
// each unk member type identifies an embedded polymorphic subobject by its offset.
// No semantic class or method name is proposed. The constructor and embedded
// constructors generate all vtable stores; ZeroInitialized models scalar defaults.
template<class T> struct ZeroInitialized {
    T value;
    __forceinline ZeroInitialized() : value(0) {}
};
class FUN_00429830 {
public:
    virtual void vf00();
    virtual void vf04();
    struct unk04_type { virtual void vf00(); int pad04[0x80/4]; } unk04;
    struct unk88_type { virtual void vf00(); int pad04[0x118/4]; } unk88;
    struct unk1A4_type { virtual void vf00(); int pad04[0x1c/4]; } unk1A4;
    struct unk1C4_type {
        virtual void vf00();
        ZeroInitialized<unsigned> unk04;
        ZeroInitialized<unsigned short> unk08;
        unsigned short unk0A;
        int pad0C[2];
    } unk1C4;
    struct unk1D8_type {
        virtual void vf00();
        ZeroInitialized<unsigned> unk04, unk08, unk0C, unk10;
    } unk1D8;
    struct unk1EC_type { virtual void vf00(); int pad04[2]; } unk1EC;
    struct unk1F8_type {
        virtual void vf00();
        ZeroInitialized<unsigned> unk04, unk08;
    } unk1F8;
    struct unk204_type { virtual void vf00(); int pad04[5]; } unk204;
    struct unk21C_type { virtual void vf00(); int pad04[0x54/4]; } unk21C;
    FUN_00429830();
};
// Initializes the embedded FESL interfaces and their scalar state.

extern int DAT_00AE1790, DAT_00AE17E8, DAT_00AE1838, DAT_00AE1880, DAT_00AE1890, DAT_00AE18C0, DAT_00AE1944, DAT_00AE1948, DAT_00AE35FC, DAT_00AE5558;
struct FeslList { void* vftable; char pad4[0x10]; void* volatile unk14; char pad18[8]; void* volatile unk20; char pad24[8]; void FUN_0041F450(); };
void __fastcall FUN_0041F450(FeslList*);
struct Inner { void FUN_0041EFD0(); char pad4[0x18]; void* unk1C; };
struct Obj { void* vftable; void* unk4; char pad8[0x80]; void* unk88; char pad8C[0x118]; void* unk1A4; char pad1A8[0x1c]; void* unk1C4; char pad1C8[0x10]; FeslList list; Inner inner; void FUN_00429940(); };
// Resets embedded list state and object dispatch tables.

struct Logger { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Print(const char*); virtual void Log(int,const char*,...); };
extern Logger* DAT_00C1D9E8;
extern const char DAT_00AE4158[];
struct ServerInfo { void FUN_0041E980(); };
struct Flags { unsigned a:3; unsigned b:1; };
__forceinline bool hasFlag(Flags* f) { return f->b ? true : false; }
struct TitleInfo; struct FrameworkParameters; struct Registrar; struct Params;
struct ClubManagerParameters { void Dump(); };
void __fastcall FUN_004240E0(TitleInfo*);
void __fastcall FUN_0041EB20(FrameworkParameters*);
void __fastcall FUN_0041F640(Registrar*);
void __fastcall FUN_0041ECD0(Params*);
void __fastcall FUN_0041F250(void*);
// Prints the configuration sections to the global logger.

// From src/ThirdParty_Fesl/0x004285A0_FUN_004285A0.cpp
// FUNCTION: 0x004285A0
void __stdcall FUN_004285A0(FeslContext* object, Entry* entries, unsigned count)
{
    int storage[8];
    char* buffer = (char*)storage;
    for (unsigned i = 0; i < count; ++i, ++entries) {
        sprintf(buffer, "keys.%d", i);
        object->FUN_00424690(buffer, entries->unk0);
        sprintf(buffer, "rankOrders.%d", i);
        object->FUN_00424580(buffer, entries->unk40);
    }
    object->FUN_00424580("keys.[]", count);
    object->FUN_00424580("rankOrders.[]", count);
}

// From src/ThirdParty_Fesl/0x004287A0_FUN_004287A0.cpp
// FUNCTION: 0x004287A0
void FeslHost::FUN_004287A0(FeslRequest* request, const char* key, int ownerType, int minRank, int maxRank, unsigned periodId, int periodPast, const char** values, unsigned count, int rankOrder)
{
    const char* txn = DAT_00BF1AFC;
    request->FUN_0041FE20();
    request->unk18 = 0x72616e6b;
    request->FUN_00424690("TXN", txn);
    FUN_00428640(request, key, ownerType, minRank, maxRank, periodId, periodPast, rankOrder);
    FUN_00428530(request, values, count);
}

// From src/ThirdParty_Fesl/0x00428870_FUN_00428870.cpp
// FUNCTION: 0x00428870
FeslObj* FUN_00428870(int param)
{
    void* mem;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        mem = DAT_00C1D9E0->allocate(12, 0);
    else
        mem = malloc(12);
    if (mem)
        return new (mem) FeslObj(param);
    return 0;
}

// From src/ThirdParty_Fesl/0x00428A90_FUN_00428A90.cpp
// FUNCTION: 0x00428A90
FeslObject* FeslObject::FUN_00428A90(FeslRegistry* registry) {
 FeslObject* self = this;
 void* volatile* p = (void* volatile*)self;
 p[1] = (void*)&DAT_00AE1A8C;
 p[2] = (void*)&DAT_00AE199C;
 p[0] = (void*)&DAT_00AE1C50;
 p[1] = (void*)&DAT_00AE1C48;
 ((void**)p)[2] = (void*)&DAT_00AE1C14;
 ((volatile int*)p)[4] = 1; ((int*)p)[5] = 0; ((int*)p)[6] = 0;
 FeslConfig* config = (FeslConfig*)DAT_00C1DA08->f14();
 int size = config->f28();
 p[3] = DirtySDK::TelemApiCreate(size, 1);
 for (int i = 0; i < 16; ++i) {
   if (!registry->entries[i]) { registry->entries[i] = (void*)(p+1); break; }
 }
 DAT_00C1DA20->FUN_004362B0((int)(p+2));
 return self;
}

// From src/ThirdParty_Fesl/0x00428E50_FUN_00428E50.cpp
// FUNCTION: 0x00428E50
void __stdcall FUN_00428E50(FeslThing* self, int param2, int param3)
{
    self->FUN_0041FE20();
    self->unk18 = 0x47444154;
    self->unk28 = 3;
    self->FUN_00424580(DAT_00AE32BC, param2);
    self->FUN_00424580(DAT_00AE32B8, param3);
}

// From src/ThirdParty_Fesl/0x00429160_FUN_00429160.cpp
// FUNCTION: 0x00429160
void __fastcall FUN_00429160(void* self, void*, FeslPacket* p, int lid, int gid, int a, int b, int c, int d, int e, int f, int g, int h) {
    (*(VirtualCall**)self)[39](self,p,a,b,c,d,e,f,g,h);
    p->FUN_00424580("LID", lid);
    p->FUN_00424580("GID", gid);
}

// From src/ThirdParty_Fesl/0x004291C0_FUN_004291C0.cpp
// FUNCTION: 0x004291C0
void __stdcall FUN_004291C0(FeslMessage* message, int param2, int param3)
{
    message->FUN_0041FE20();
    (message->unk18 = 0x45434E4C, message->unk28 = 3, message)->FUN_00424580("LID", param2);
    message->FUN_00424580("GID", param3);
}

// From src/ThirdParty_Fesl/0x00429200_FUN_00429200.cpp
// FUNCTION: 0x00429200
void __stdcall FUN_00429200(FeslMsg* msg, int lid, int gid, bool allowed, int pid, int reason)
{
    int storage[7];
    char* buf = (char*)storage;
    msg->FUN_0041FE20();
    msg->unk18 = 0x45475253;
    msg->unk28 = 3;
    msg->FUN_00424580("LID", lid);
    msg->FUN_00424580("GID", gid);
    msg->FUN_00424580("ALLOWED", allowed ? 1 : 0);
    msg->FUN_00424580("PID", pid);
    sprintf(buf, "%d", reason);
    if (!allowed)
        msg->FUN_00424690("REASON", buf);
}

// From src/ThirdParty_Fesl/0x004292A0_FUN_004292A0.cpp
// FUNCTION: 0x004292A0
void __stdcall FUN_004292A0(FeslBuf* buf, int lid, int gid, int pid, FeslPair* pairs, int count) {
 buf->Reset();
 buf->unk18 = 0x50454e54;
 buf->unk28 = 3;
 buf->FUN_00424580("LID", lid);
 buf->FUN_00424580("GID", gid);
 buf->FUN_00424580("PID", pid);
 for (int i = 0; i < count; ++i) {
  struct { int words[16]; } storage;
  char* name = (char*)&storage;
  name[0] = 0;
  memset(name + 1, 0, 63);
  sprintf(name, "P-%s", pairs[i].name);
  buf->FUN_00424690(name, pairs[i].value);
 }
}

// From src/ThirdParty_Fesl/0x00429830_FUN_00429830.cpp
// FUNCTION: 0x00429830
FUN_00429830::FUN_00429830() {}

// From src/ThirdParty_Fesl/0x00429940_FUN_00429940.cpp
// FUNCTION: 0x00429940
void Obj::FUN_00429940() {
    Inner* p = &inner;
    inner.unk1C = &DAT_00AE18C0;
    p->FUN_0041EFD0();
    FeslList* l = &list;
    _ReadWriteBarrier();
    list.unk20 = &DAT_00AE1890;
    list.unk14 = &DAT_00AE1880;
    _ReadWriteBarrier();
    l->vftable = &DAT_00AE35FC;
    FUN_0041F450(l);
    l->vftable = &DAT_00AE1944;
    unk1C4 = &DAT_00AE5558;
    unk1A4 = &DAT_00AE1838;
    _ReadWriteBarrier();
    unk88 = &DAT_00AE17E8;
    unk4 = &DAT_00AE1790;
    vftable = &DAT_00AE1948;
}

// From src/ThirdParty_Fesl/0x004299C0_FUN_004299C0.cpp
// FUNCTION: 0x004299C0
void __fastcall FUN_004299C0(char* self, void*, const char* name) {
 Logger* log = DAT_00C1D9E8;
 log->Log(0, DAT_00AE4158, name);
 log->Print("---------------------------------------\n");
 ((ServerInfo*)(self+0x88))->FUN_0041E980();
 log->Print("\n");
 FUN_004240E0((TitleInfo*)(self+4));
 log->Print("\n");
 FUN_0041EB20((FrameworkParameters*)(self+0x1a4));
 log->Print("\n");
 FUN_0041F640((Registrar*)(self+0x1d8));
 log->Print("\n");
 FUN_0041ECD0((Params*)(self+0x1ec));
 log->Print("\n");
 Logger* other = DAT_00C1D9E8;
 other->Print("  AssociationManagerParameters:\n");
 other->Log(0, "\tRECENT_PLAYERS_LIST:\n\t\tPresence: %s\n", hasFlag((Flags*)(self+0x1fc)) ? "YES" : "NO");
 log->Print("\n");
 ((ClubManagerParameters*)(self+0x204))->Dump();
 log->Print("\n");
 FUN_0041F250(self+0x21c);
 log->Print("---------------------------------------\n");
}
