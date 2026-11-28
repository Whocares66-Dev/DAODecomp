#include <stdlib.h>
#include <string.h>
#include "Fesl/Allocator.h"

struct FeslUnknown
{
    int pad[19];
    int unk4C;
    void Set(int value);
};

extern "C" int printf(const char *, ...);

extern Fesl::Allocator *DAT_00C1D9E0;
struct FeslObjBase
{
    virtual void f0();
    int a, b;
    FeslObjBase() : a(0), b(0)
    {
    }
};
struct FeslObj : FeslObjBase
{
    virtual void f0();
};
struct Holder
{
    void FUN_0041F530(FeslObj *o);
    void FUN_00424260();
};
static __forceinline void *FeslAlloc(int n)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->vf07_Allocate(n, 0);
    return malloc(n);
}
inline void *operator new(size_t, void *p)
{
    return p;
}
// Allocates and initializes an object before passing it to the receiving
// object.

struct FeslObject2
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual unsigned f12();
};
struct FeslObject1
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual FeslObject2 *f5();
};
extern FeslObject1 *DAT_00C1DA08;
struct FeslObject
{
    char pad0[0x38];
    int unk38;
    void FUN_0041FA90(unsigned);
    void FUN_0041FC90(unsigned);
    int FUN_004244D0(unsigned, unsigned);
};
// Allocates a rounded size or forwards the second argument depending on state.

namespace DirtySDK
{
int TagFieldGetString(int, char *, int, const char *);
}
struct UnnamedRecord
{
    bool FUN_00420780(const UnnamedRecord &);
};
extern UnnamedRecord DAT_00BF175C;
struct TagFieldOwner
{
    int FUN_0041FC40(const char *);
    void FUN_0041FDE0(const char *, char *, int);
};
struct FeslCallback
{
    void FUN_004213E0(TagFieldOwner *, int);
};
struct FUN_00424FC0_Type
{
    char pad[16];
    FeslCallback callback;
    char pad2[20];
    int unk28;
};
struct Service
{
    virtual void f0();
    virtual UnnamedRecord *f1(TagFieldOwner *);
};
struct ServiceManager
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual Service *f5(int, TagFieldOwner *);
};
struct Logger
{
    void **vtable;
};
extern Logger *DAT_00C1D9E8;
#pragma pack(push, 1)
struct Buffer
{
    char first;
    int a, b, c, d, e, f, g;
    short h;
    char last;
};
#pragma pack(pop)
struct FUN_00424FC0_Class
{
    char pad[0x18];
    int unk18;
    char pad1[0xc];
    ServiceManager *unk28;
    char pad2[0x33a4];
    int unk33D0;
    FUN_00424FC0_Type *FUN_004209A0(UnnamedRecord *);
    FUN_00424FC0_Type *FUN_00424A80(char *);
    bool FUN_00424B90(TagFieldOwner *);
};
// Dispatches a transaction to its registered handler.

struct Entry00425020
{
    int key;
    int data[22];
};
struct Table00425020
{
    int pad[11];
    Entry00425020 *first;
    Entry00425020 *last;
    Entry00425020 *Find(int key);
};
// Returns the matching entry, or null.

struct Helper
{
    void FUN_004226B0(int);
};
struct Param
{
    int pad0[21];
    Helper *helper;
    int pad22;
    int unk58;
};
struct Owner
{
    int pad[4];
    int unk10;
    void FUN_00425060(Param *);
};
// Clears a record and releases its helper.

struct FUN_00425240_Data
{
    int pad0[7];
    unsigned int unk1C;
};

struct FeslTagFields
{
    int Find(const char *tag);
};
extern const char *DAT_00BF1484;
namespace DirtySDK
{
int TagFieldGetNumber(int field, int defaultValue);
}

struct FeslContext
{
    int FUN_0041FC40(const char *value);
};
extern const char *PTR_s_localizedMessage_00bf1488;
namespace DirtySDK
{
void __cdecl TagFieldGetString(void *, void *, void *, const char *);
}

// Looks up the localized message field and copies it into the output buffer.

// Builds a flag word from the low 24 bits of the object's word at +0x24: bit 31
// always, bit 28/29 from the two byte arguments.

struct Obj24
{
    char pad0[0x24];
    unsigned int word24;
};

// From src/ThirdParty_Fesl/0x00424B90_FUN_00424B90.cpp
// FUNCTION: 0x00424B90
bool FUN_00424FC0_Class::FUN_00424B90(TagFieldOwner *field)
{
    Service *service = unk28->f5(unk33D0, field);
    if (!service)
    {
        Buffer buf = {0};
        int txn = field->FUN_0041FC40("TXN");
        if (txn)
            DirtySDK::TagFieldGetString(txn, (char *)&buf, 32, "");
        else
            buf.first = 0;
        ((void(__cdecl *)(Logger *, int, const char *, ...))DAT_00C1D9E8->vtable[5])(
            DAT_00C1D9E8, 0, "Received serviceless TXN: %s\n", (char *)&buf);
        return false;
    }
    UnnamedRecord *record = service->f1(field);
    if (record)
    {
        FUN_00424FC0_Type *result;
        if (record->FUN_00420780(DAT_00BF175C))
        {
            Buffer buf = {0};
            field->FUN_0041FDE0("chunkTxn", (char *)&buf, 32);
            result = FUN_00424A80((char *)&buf);
        }
        else
            result = FUN_004209A0(record);
        if (result)
        {
            ++unk18;
            result->callback.FUN_004213E0(field, result->unk28);
            --unk18;
            return true;
        }
    }
    return false;
}

// From src/ThirdParty_Fesl/0x00425020_FUN_00425020.cpp
// FUNCTION: 0x00425020
Entry00425020 *Table00425020::Find(int key)
{
    unsigned count = last - first;
    unsigned i = 0;
    if (count != 0)
    {
        Entry00425020 *p = (Entry00425020 *volatile &)first;
        do
        {
            if (p->key == key)
                return p;
            ++i;
            ++p;
        } while (i < count);
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00425060_FUN_00425060.cpp
// FUNCTION: 0x00425060
void Owner::FUN_00425060(Param *p)
{
    if (*reinterpret_cast<int *>(p) == unk10)
        unk10 = 0;
    if (p->helper)
        p->helper->FUN_004226B0(1);
    int *v = reinterpret_cast<int *>(p);
    v[1] = 0;
    v[0] = 0;
    v[14] = 0;
    v[15] = 0;
    v[20] = 0;
    v[21] = 0;
    v[19] = 0;
    v[8] = 0;
    v[9] = 0;
    int z = 0;
    memset(v + 10, 0, 16);
    v[2] = z;
    v[3] = z;
    memset(v + 4, 0, 16);
    v[22] = z;
}
