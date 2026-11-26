#include <string.h>
#include <stdlib.h>

typedef void (__cdecl *Callback3)(struct Entry*,int,int);
typedef void (__cdecl *Callback2)(int,int);
struct FUN_0041E300 { void Remove(int); };
struct EntryData { void* unk0; int unk4; int (__cdecl *unk8)(EntryData*); void (__cdecl *unkC)(EntryData*); char unk10[1]; };
struct Entry { void (__cdecl *unk0)(Entry*,int,int); int unk4; void (__cdecl *unk8)(int,int); int unkC, unk10, unk14, unk18; EntryData* unk1C; };
struct Logger { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void __cdecl log(int,const char*,...); };
extern Logger* DAT_00C1D9E8;
// These two interface vptrs and their offsets are established by 0x00428380.
struct FeslBaseA { virtual ~FeslBaseA() throw(); };
struct FeslBaseB { virtual ~FeslBaseB() throw(); virtual void FUN_00428290(int); };
struct FeslDerived : FeslBaseA, FeslBaseB {
 Entry entries[4]; int count; FUN_0041E300* manager;
 virtual void FUN_00428290(int);
};
// Processes completed entries and clears their callbacks.

extern "C" int __cdecl printf(const char*, ...);
typedef struct { void* unk0[7]; void* (__thiscall *allocate)(void*, unsigned, int); } AllocatorVtable;
typedef struct { AllocatorVtable* vtable; } Allocator;
extern Allocator* DAT_00C1D9E0;
typedef struct { void* FUN_00427EC0(int); } Object;
// Allocates and initializes a 0x17c-byte object.

class FeslRequest {
public:
    char pad0[0x18];
    unsigned unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, int);
};

extern const char* DAT_00BF1AF0;

// Stand-in for the class of ecx (this); its name is not in the packet.
class FeslOwner {
public:
    void FUN_00428640(FeslRequest* request, const char* key, int ownerType, int minRank, int maxRank, unsigned periodId, int periodPast, int rankOrder);
    void FUN_00428730(FeslRequest* request, const char* key, int minRank, int maxRank, unsigned periodId, int periodPast, int rankOrder);
};

namespace DirtySDK {
    char* NetConnGetMacAddressString();
}

struct FeslObject;
struct Callback;

void FUN_00431FA0(Callback*, int, int);

struct Callback {
    void (*invoke)(Callback*, int, int);
    FeslObject* object;
    unsigned words[4];

    __forceinline Callback(FeslObject* target, const void* method, unsigned size) {
        memset(words, 0, sizeof(words));
        invoke = FUN_00431FA0;
        object = target;
        memcpy(words, method, size);
    }
};

__forceinline const char* Environment(int mode) {
    switch (mode) {
    case 0:  return "stest";
    case 1:  return "";
    case 2:  return "scert";
    default: return "";
    }
}

struct Service {
    virtual void vf00();
    virtual void vf04(const char* host, int port, const Callback& callback);
    virtual void vf08(const char*, const char* locale, const char* environment,
                      int port, const Callback& callback);
};

struct Connection {
    virtual void vf00();
    virtual const char* vf04();
    virtual void vf08();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual const char* vf24();

    char pad4[0x110];
    int mode;
};

struct Provider {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual Connection* vf0C();
};

struct State {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
};

struct Controller {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int, int*);
};

struct Context {
    char pad0[0x33C0];
    Controller* controller;
};

struct Manager {
    char* FUN_00431850();
};

extern Provider* DAT_00C1DA08;
extern Manager* DAT_00C1DA20;

#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FeslObject {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual State* vf6C();

    Service* service;
    char pad8[0x40];
    char mac[0x20];
    char pad68[0x78];
    Context* context;

    void FUN_00423460(short, int);
    void FUN_00428940();
};

// Records the MAC address and starts a connection using the configured host or environment.

namespace Fesl {
class FeslDateTime {
public:
    char pad0[0x18];
    unsigned int unk18;
    char pad1[0x0c];
    unsigned int unk28;
    void Reset();
};
}

struct FeslBuf {
    int unk0, unk4, unk8;
    char* cur;
    int unk10, unk14;
    int unk18, unk1C;
    int unk20;
    int unk24;
    int unk28;
    void Reset();
    void FUN_00424690(const char* key, const char* value);
};

extern const char* PTR_DAT_00bf13ac;

// Builds a FESL connect request ("PROT", "PROD", "VERS", "PLAT", "LOCALE", "SDKVERSION").

struct FeslThing { char pad0[0x18]; int unk18; char pad1[0x0c]; int unk28; void Init(); void Set(const char*, const char*); };

struct JoinTarget {
    void FUN_00424690(const char*, const char*);
};

// Sends the JOIN token corresponding to a status value.

struct FeslUnknown_0041FE20 {
    int pad0[6];
    int unk18;
    int pad1C[3];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char*, unsigned);
    void FUN_00424690(const char*, const char*);
};

struct FeslAttrSource {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void v22(FeslUnknown_0041FE20*, const char*, const char*);
};

struct FeslUnknown_00428E90 {
    void FUN_00428E90(FeslUnknown_0041FE20*, int);
    void FUN_00428F80(FeslUnknown_0041FE20*, unsigned, unsigned, const char*, FeslAttrSource*, int, const char*);
};

extern const char DAT_00ADFF52[];

// Builds a MAGU request with LID, GID, NAME, optional B-U- attributes, JOIN status, and optional RT.

typedef struct {
    char unk0[0x18];
    int unk18;
    char unk1C[0xc];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char*, int);
} Record;
typedef struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c();
    virtual void f50(); virtual void f54();
    virtual void f58(Record*, const char*, const char*);
} Interface;
// Initializes a record and sends it to the supplied interface.

struct FeslPacket {
    int pad[6];
    int unk18;
    int pad1C[3];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char*, int);
};
struct FeslInterface {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4C();
    virtual void f50(); virtual void f54(); virtual void f58(FeslPacket*, const char*, const char*);
};
// Initializes a packet with identifiers and submits it through an interface.

extern const char DAT_00AE32B8[];
extern const char DAT_00AE32BC[];
extern const char DAT_00AE3FC4[];
struct FeslMessage {
    int pad0[6];
    int unk18;
    int pad1C[3];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char*, int);
};

// From src/ThirdParty_Fesl/0x00428290_FUN_00428290.cpp
// FUNCTION: 0x00428290
void FeslDerived::FUN_00428290(int unused) {
 EntryData** cursor = &entries[0].unk1C;
 int i=4; do {
  Entry* p = (Entry*)(cursor - 7);
  if (((*((Callback3*)(cursor -7))) || (*((Callback2*)(cursor -5)))) && (*cursor) && (*cursor)->unk8((*cursor))) {
   --count;
   if (count < 1) manager->Remove((int)static_cast<FeslBaseB*>(this));
   int address=(*cursor)->unk4; int port=(*((int*)(cursor -1)));
   if ((*((Callback3*)(cursor -7)))) (*((Callback3*)(cursor -7)))(p,port,address);
   else if ((*((Callback2*)(cursor -5)))) (*((Callback2*)(cursor -5)))(port,address);
   Logger* logger=DAT_00C1D9E8;
   logger->log(0x100,"name: %s,port: %d,address: %d\n",(*cursor)->unk10,(*((int*)(cursor -1))),(*cursor)->unk4);
   (*cursor)->unkC((*cursor));
   (*((Callback3*)(cursor -7)))=0; (*((int*)(cursor -6)))=0; memset(&(*((Callback2*)(cursor -5))),0,16); (*((int*)(cursor -1)))=0; (*cursor)=0;
  }
 cursor += 8; } while (--i);
}

// From src/ThirdParty_Fesl/0x00428400_FUN_00428400.cpp
// FUNCTION: 0x00428400
void* FUN_00428400(int arg) {
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    void* p;
    if (DAT_00C1D9E0) p = DAT_00C1D9E0->vtable->allocate(DAT_00C1D9E0, 0x17c, 0);
    else p = malloc(0x17c);
    if (p) return ((Object*)p)->FUN_00427EC0(arg);
    return 0;
}

// From src/ThirdParty_Fesl/0x00428730_FUN_00428730.cpp
// FUNCTION: 0x00428730
void FeslOwner::FUN_00428730(FeslRequest* request, const char* key, int minRank, int maxRank, unsigned periodId, int periodPast, int rankOrder)
{
    const char* pcVar1 = DAT_00BF1AF0;
    request->FUN_0041FE20();
    request->unk18 = 0x72616e6b;
    request->FUN_00424690("TXN", pcVar1);
    this->FUN_00428640(request, key, 1, minRank, maxRank, periodId, periodPast, rankOrder);
    request->FUN_00424580("includeUser", 1);
}

// From src/ThirdParty_Fesl/0x00428940_FUN_00428940.cpp
// FUNCTION: 0x00428940
void FeslObject::FUN_00428940() {
    const char* macAddress = DirtySDK::NetConnGetMacAddressString();
    strncpy(mac, macAddress, sizeof(mac) - 1);
    vf6C()->vf0C();
    context->controller->vf08(1, 0);

    Connection* connection = DAT_00C1DA08->vf0C();
    const char* host = connection->vf24();
    int port = connection->vf0C();

    typedef void (FeslObject::*Method)(short, int);
    Method method;
    if (*host) {
        method = &FeslObject::FUN_00423460;
        service->vf04(host, port, Callback(this, &method, sizeof(method)));
        return;
    }

    const char* locale = DAT_00C1DA20->FUN_00431850() + 0x44A;
    method = &FeslObject::FUN_00423460;
    service->vf08(connection->vf04(), locale, Environment(connection->mode), port,
                  Callback(this, &method, sizeof(method)));
}

// From src/ThirdParty_Fesl/0x00428C10_FUN_00428C10.cpp
// FUNCTION: 0x00428C10
void __stdcall FUN_00428C10(Fesl::FeslDateTime* value)
{
    value->Reset();
    value->unk18 = 0x50494e47;
    value->unk28 = 3;
}

// From src/ThirdParty_Fesl/0x00428C30_FUN_00428C30.cpp
// FUNCTION: 0x00428C30
void __stdcall FUN_00428C30(FeslBuf* __restrict buf, const char* prod, const char* vers, const char* plat, const char* locale, const char* sdk)
{
    buf->Reset();
    buf->unk18 = 0x434f4e4e;
    buf->unk28 = 3;
    buf->FUN_00424690("PROT", PTR_DAT_00bf13ac);
    buf->FUN_00424690("PROD", prod);
    buf->FUN_00424690("VERS", vers);
    if (plat && strlen(plat) != 0)
        buf->FUN_00424690("PLAT", plat);
    buf->FUN_00424690("LOCALE", locale);
    buf->FUN_00424690("SDKVERSION", sdk);
}

// From src/ThirdParty_Fesl/0x00428CE0_FUN_00428CE0.cpp
// FUNCTION: 0x00428CE0
void __stdcall FUN_00428CE0(FeslThing* self, const char* a, const char* b, const char* c, const char* d, const char* e) {
 self->Init(); self->unk18=0x55534552; self->unk28=3;
 self->Set("CID",a); self->Set("MAC",b); self->Set("SKU",c); self->Set("LKEY",d); self->Set("NAME",e);
}

// From src/ThirdParty_Fesl/0x00428E90_FUN_00428E90.cpp
// FUNCTION: 0x00428E90
void __stdcall FUN_00428E90(JoinTarget* object, int status)
{
    switch (status) {
    case 0: object->FUN_00424690("JOIN", "O"); break;
    case 1: object->FUN_00424690("JOIN", "W"); break;
    case 2: object->FUN_00424690("JOIN", "C"); break;
    }
}

// From src/ThirdParty_Fesl/0x00428F80_FUN_00428F80.cpp
// FUNCTION: 0x00428F80
void FeslUnknown_00428E90::FUN_00428F80(FeslUnknown_0041FE20* cfg, unsigned lid, unsigned gid, const char* name, FeslAttrSource* attr, int status, const char* rt)
{
    cfg->FUN_0041FE20();
    cfg->unk18 = 0x5547414d;
    cfg->unk28 = 3;
    cfg->FUN_00424580("LID", lid);
    cfg->FUN_00424580("GID", gid);
    cfg->FUN_00424690("NAME", name);
    if (attr) {
        attr->v22(cfg, "B-U-", DAT_00ADFF52);
    }
    FUN_00428E90(cfg, status);
    if (rt) {
        cfg->FUN_00424690("RT", rt);
    }
}

// From src/ThirdParty_Fesl/0x00429020_FUN_00429020.cpp
// FUNCTION: 0x00429020
void __stdcall FUN_00429020(Record* record, int lid, int gid, Interface* target)
{
    record->FUN_0041FE20();
    record->unk18 = 0x55474445;
    record->unk28 = 3;
    record->FUN_00424580("LID", lid);
    record->FUN_00424580("GID", gid);
    target->f58(record, "D-", "");
}

// From src/ThirdParty_Fesl/0x00429080_FUN_00429080.cpp
// FUNCTION: 0x00429080
void __stdcall FUN_00429080(FeslPacket* p, int a, int b, int c, FeslInterface* iface, int d) {
    p->FUN_0041FE20();
    p->unk18 = 0x55504c41;
    p->unk28 = 3;
    p->FUN_00424580("LID", a);
    p->FUN_00424580("GID", b);
    p->FUN_00424580("PID", c);
    p->FUN_00424580("HMO", d);
    iface->f58(p, "P-", "");
}

// From src/ThirdParty_Fesl/0x00429100_FUN_00429100.cpp
// FUNCTION: 0x00429100
void __stdcall FUN_00429100(FeslMessage* message, int param2, int param3, char param4)
{
    message->FUN_0041FE20();
    message->unk18 = 0x55425241;
    message->unk28 = 3;
    message->FUN_00424580(DAT_00AE32BC, param2);
    message->FUN_00424580(DAT_00AE32B8, param3);
    message->FUN_00424580(DAT_00AE3FC4, param4 != 0);
}
