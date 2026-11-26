#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// Stores a 64-byte string at +0x90 and an int at +0x110.
class FeslHolder {
public:
    void FUN_00428130(const char* src, int value);

    char pad0[0x90];
    char text90[0x80];
    int value110;
};

char* __cdecl strncpy(char* dst, const char* src, size_t count);

#pragma pack(push, 1)
struct Copy99 {
    unsigned int words[24];
    unsigned short tailWord;
    unsigned char tailByte;
};
#pragma pack(pop)

// Copies a 99-byte block to the object at +0x118.
struct ObjectAtThis {
    void FUN_004281A0(const Copy99& source);
};

namespace DirtySDK { int SocketLookup(int, int); }
struct Data { int v[6]; };
struct Entry { Data data; int value; int lookup; };
struct Registry { int pad[2]; void* slots[16]; };
struct State { int pad; int unk4; Entry entries[4]; int count; Registry* registry; };
__forceinline int FindEntry(State* self) {
    int i = 0;
    Entry* entry = self->entries;
    do {
        if (!entry->data.v[0] && !entry->data.v[2]) return i;
        ++i;
        ++entry;
    } while (i < 4);
    return -1;
}
// Adds an entry and registers the containing object on its first entry.

struct FUN_0041E300 {
    int pad0[2];
    int entries[16];
    void Remove(int value);
};

namespace Fesl {
struct Allocator {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void Free(void* p, unsigned flags);
};
}
extern Fesl::Allocator* DAT_00C1D9E0;

struct FeslBaseA {
    virtual ~FeslBaseA() throw() {}
};
struct FeslBaseB {
    virtual ~FeslBaseB() throw() {}
};

struct FeslMid : FeslBaseA, FeslBaseB {
    static void operator delete(void* p) {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->Free(p, 0);
        else
            free(p);
    }
};

struct FeslDerived : FeslMid {
    char pad[0x88 - 8];
    int count;
    FUN_0041E300* table;
    virtual ~FeslDerived() throw() {
        if (count > 0)
            table->Remove((int)static_cast<FeslBaseB*>(this));
    }
    FeslDerived* Destroy(unsigned char flags);
};

class TagFieldOwner {
public:
    int FUN_0041FC40(const char* key);
};

namespace DirtySDK {
    void __cdecl TagFieldGetString(int field, char* buffer, int capacity, const char* fallback);
}

struct FeslEntry {
    int unk0;
    const char* unk4;
};

extern FeslEntry* DAT_00BF1358[];

__forceinline bool ReadTxn(TagFieldOwner* owner, int* buffer) {
    int field = owner->FUN_0041FC40("TXN");
    if (field) {
        DirtySDK::TagFieldGetString(field, reinterpret_cast<char*>(buffer), 32, "");
        return true;
    }
    return false;
}

// Finds the entry whose name matches the TXN tag.

struct FeslObject {
    void SetValue(const char*, const char*);
    void SetCount(const char*, unsigned);
};
extern const char DAT_00AE3BB0[];
extern const char DAT_00AE3BB8[];

class FeslRequest {
public:
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, int);
};
int FUN_0041E160(unsigned value);

// Adds key and ranking parameters to the request.

struct TxnObject {
    int unk00[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};
extern char* DAT_00BF1AE4;

struct FUN_004286D0_this {
    void FUN_00428640(TxnObject*, int, int, int, int, int, int, int);
    void Forward(TxnObject*, int, int, int, int, int, int, int);
};

// Forwards a transaction setup to the transaction object.

struct FeslObj
{
	void FUN_0041fe20();
	void FUN_00424690(const char *name, const char *value);
	void FUN_00424580(const char *name, unsigned value);
	char _pad[0x20];
};

unsigned FUN_0041e160(unsigned value);
extern char *DAT_00bf1b08;

// Stand-in: the class is unknown; the only member used is the counter at +8.
class FeslStandIn {
public:
    char pad0[8];
    unsigned int unk08;
    void FUN_00423400(unsigned int index, unsigned char* value);
    void FUN_004288E0(unsigned char* value);
};

struct FeslPacket {
    int pad0[6];
    int type;
    int pad1[3];
    int state;

    void FUN_0041FE20();
};

struct Obj {
    void Init();
    int pad0[6];
    int tag;
    int pad1[1];
    int unk20;
    int pad2[1];
    int unk28;
};

// From src/ThirdParty_Fesl/0x00428130_FUN_00428130.cpp
// FUNCTION: 0x00428130
void FeslHolder::FUN_00428130(const char* src, int value) {
    strncpy((char*)this + 0x90, src, 0x40);
    this->value110 = value;
}

// From src/ThirdParty_Fesl/0x004281A0_FUN_004281A0.cpp
// FUNCTION: 0x004281A0
void ObjectAtThis::FUN_004281A0(const Copy99& source)
{
    *(Copy99*)((char*)this + 0x118) = source;
}

// From src/ThirdParty_Fesl/0x004281D0_FUN_004281D0.cpp
// FUNCTION: 0x004281D0
int __fastcall FUN_004281D0(State* self, void*, int host, int value, const Data* data) {
    if (self->count < 4) {
        int i = FindEntry(self);
        self->entries[i].data = *data;
        self->entries[i].value = value;
        self->entries[i].lookup = DirtySDK::SocketLookup(host, 10000);
        ++self->count;
        if (self->count == 1) {
            void* ptr = &self->unk4;
            Registry* registry = self->registry;
            for (int k = 0; k < 16; ++k) {
                if (!registry->slots[k]) { registry->slots[k] = ptr; break; }
            }
        }
        return 0;
    }
    return -1;
}

// From src/ThirdParty_Fesl/0x00428380_FUN_00428380.cpp
// FUNCTION: 0x00428380
FeslDerived* FeslDerived::Destroy(unsigned char flags) {
    this->FeslDerived::~FeslDerived();
    if (flags & 1)
        FeslMid::operator delete(this);
    return this;
}

// From src/ThirdParty_Fesl/0x00428480_FUN_00428480.cpp
// FUNCTION: 0x00428480
FeslEntry* __stdcall FUN_00428480(TagFieldOwner* owner) {
    int buffer[8];
    if (!ReadTxn(owner, buffer))
        return 0;

    FeslEntry** entry = DAT_00BF1358;
    while (*entry) {
        if (strcmp((*entry)->unk4, reinterpret_cast<char*>(buffer)) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00428530_FUN_00428530.cpp
// FUNCTION: 0x00428530
// Writes indexed keys and their count to the Fesl object.
void __stdcall FUN_00428530(FeslObject* object, const char** values, unsigned count)
{
    int keyStorage[8];
    char* key = (char*)keyStorage;
    unsigned i = 0;
    if (count > 0) {
        do {
            sprintf(key, DAT_00AE3BB0, i);
            object->SetValue(key, values[i]);
            ++i;
        } while (i < count);
    }
    object->SetCount(DAT_00AE3BB8, count);
}

// From src/ThirdParty_Fesl/0x00428640_FUN_00428640.cpp
// FUNCTION: 0x00428640
void __stdcall FUN_00428640(FeslRequest* request, const char* key, int ownerType, int minRank, int maxRank, unsigned periodId, int periodPast, int rankOrder)
{
    request->FUN_00424690("key", key);
    request->FUN_00424580("ownerType", ownerType);
    request->FUN_00424580("minRank", minRank);
    request->FUN_00424580("maxRank", maxRank);
    request->FUN_00424580("periodId", FUN_0041E160(periodId));
    request->FUN_00424580("periodPast", periodPast);
    request->FUN_00424580("rankOrder", rankOrder);
}

// From src/ThirdParty_Fesl/0x004286D0_FUN_004286D0.cpp
// FUNCTION: 0x004286D0
void FUN_004286D0_this::Forward(TxnObject* obj, int a, int b, int c,
                               int d, int e, int f, int g)
{
    char* global = DAT_00BF1AE4;
    obj->FUN_0041FE20();
    obj->unk18 = 0x72616e6b;
    obj->FUN_00424690("TXN", global);
    FUN_00428640(obj, a, b, c, d, e, f, g);
}

// From src/ThirdParty_Fesl/0x00428810_FUN_00428810.cpp
// FUNCTION: 0x00428810
void __stdcall FUN_00428810(FeslObj *param_1, const char *param_2, unsigned param_3)
{
	char *pcVar1 = DAT_00bf1b08;
	param_1->FUN_0041fe20();
	*(unsigned *)((char *)param_1 + 0x18) = 0x72616e6b;
	param_1->FUN_00424690("TXN", pcVar1);
	param_1->FUN_00424690("key", param_2);
	unsigned uVar2 = FUN_0041e160(param_3);
	param_1->FUN_00424580("periodId", uVar2);
}

// From src/ThirdParty_Fesl/0x004288E0_FUN_004288E0.cpp
// FUNCTION: 0x004288E0
void FeslStandIn::FUN_004288E0(unsigned char* value)
{
    unsigned int old = this->unk08;
    this->unk08 = old + 1;
    this->FUN_00423400(old, value);
}

// From src/ThirdParty_Fesl/0x00428BC0_FUN_00428BC0.cpp
// FUNCTION: 0x00428BC0
void __stdcall FUN_00428BC0(FeslPacket* packet)
{
    packet->FUN_0041FE20();
    packet->type = 0x524c5354;
    packet->state = 3;
}

// From src/ThirdParty_Fesl/0x00428BE0_FUN_00428BE0.cpp
// FUNCTION: 0x00428BE0
void __stdcall FUN_00428BE0(Obj* p, int a, int c) {
    p->Init();
    p->tag = 0x47444154;
    p->unk28 = 3;
    p->unk20 = -0x70;
}
