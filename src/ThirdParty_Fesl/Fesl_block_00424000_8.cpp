// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR-
#include <stdio.h>
class TagFieldOwner
{
  public:
    const char *FUN_0041FC40(const char *);
};
namespace DirtySDK
{
int TagFieldGetNumber(const char *, int);
void TagFieldGetString(const char *, char *, int, const char *);
} // namespace DirtySDK
typedef struct
{
    virtual void unused();
    virtual void Set(const char *);
} DateValue;
typedef struct
{
    char name[32];
    unsigned low, high;
    int valid;
    int unk2c;
    int count;
    DateValue date;
} Achievement;
typedef struct
{
    TagFieldOwner *owner;
    int index;
    bool FUN_004263A0(Achievement *);
} FeslIterator;

#include <stdlib.h>
#include "Fesl/Allocator.h"

class ServiceHubImpl;
extern Fesl::Allocator *DAT_00C1D9E0;

// Local layout names for the RTTI-less interfaces. The primary table at
// 0x00AE3A20 includes the builders for the "fsys" system transactions.
struct __declspec(novtable) FeslTransactionInterface
{
    virtual void *vf00() = 0;
    virtual void *vf04(void *) = 0;
    virtual ~FeslTransactionInterface() throw()
    {
    }
    virtual void vf0C() = 0;
    virtual void vf10(void *, const char *, const char *, const char *, const char *, const char *, const char *,
                      const char *) = 0;
    virtual void vf14(void *, int, const char *) = 0;
    virtual void vf18(void *) = 0;
    virtual void vf1C(void *) = 0;
    virtual void vf20(void *) = 0;
};

// At +4 the constructor installs 0x00AE282C, then 0x00AE3A10.
// The last slot returns the ServiceHubImpl pointer.
struct FeslServiceInterface
{
    virtual void *vf00() = 0;
    virtual void *vf04(void *) = 0;
    virtual ~FeslServiceInterface() throw()
    {
    } // 0x00421660 frees only
    virtual ServiceHubImpl *GetHub()
    {
        return hub;
    }

    ServiceHubImpl *hub;
    __forceinline FeslServiceInterface(ServiceHubImpl *owner) throw() : hub(owner)
    {
    }
};

// At +0x0C the constructor installs 0x00AE1A8C, then 0x00AE3A08.
// Its callback at 0x0042E9D0 reads the state and returns with ret 0x0C.
struct FeslStateListener
{
    virtual ~FeslStateListener() throw()
    {
    } // 0x0041D440 frees only
    virtual void OnState(int state, unsigned, unsigned) = 0;
};

struct FeslObject : FeslTransactionInterface, FeslServiceInterface, FeslStateListener
{
    virtual void *vf00();
    virtual void *vf04(void *);
    virtual ~FeslObject() throw()
    {
    } // 0x00427390 restores the bases only
    virtual void vf0C();
    virtual void vf10(void *, const char *, const char *, const char *, const char *, const char *, const char *,
                      const char *);
    virtual void vf14(void *, int, const char *);
    virtual void vf18(void *);
    virtual void vf1C(void *);
    virtual void vf20(void *);
    virtual void OnState(int state, unsigned, unsigned);

    // Its only caller passes this in ECX. The method initializes a shared
    // message table, so its own body has no need to read this.
    void FUN_00422740() throw();

    bool unk10;
    bool unk11;

    __forceinline FeslObject(ServiceHubImpl *owner) throw() : FeslServiceInterface(owner)
    {
        unk11 = false;
        unk10 = false;
        FUN_00422740();
    }

    static __forceinline void *operator new(size_t size) throw()
    {
        if (!DAT_00C1D9E0)
        {
            printf("no FESL allocator defined\n");
        }
        return DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(size, 0) : malloc(size);
    }
};

// From src/ThirdParty_Fesl/0x004263A0_FUN_004263A0.cpp
// Reads the next achievement's owner, count, name and date.
// FUNCTION: 0x004263A0
bool FeslIterator::FUN_004263A0(Achievement *out)
{
    struct Buffer64
    {
        int data[16];
    };
    struct Buffer32
    {
        int data[8];
    };
    Buffer64 keybuf, valuebuf;
    Buffer32 datebuf;
    char *key = (char *)&keybuf;
    char *value = (char *)&valuebuf;
    char *date = (char *)&datebuf;
    sprintf(key, "achievements.%d.ownerId", index);
    unsigned __int64 id = -1;
    const char *field = owner->FUN_0041FC40(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, value, 64, "");
        sscanf(value, "%I64d", &id);
    }
    if (id == (unsigned __int64)-1)
        return false;
    out->high = (unsigned)(id >> 32);
    out->low = (unsigned)id;
    out->valid = 1;
    sprintf(key, "achievements.%d.count", index);
    field = owner->FUN_0041FC40(key);
    out->count = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    sprintf(key, "achievements.%d.name", index);
    field = owner->FUN_0041FC40(key);
    if (field)
        DirtySDK::TagFieldGetString(field, out->name, 32, "");
    else
        out->name[0] = 0;
    date[0] = 0;
    sprintf(key, "achievements.%d.date", index);
    field = owner->FUN_0041FC40(key);
    if (field)
        DirtySDK::TagFieldGetString(field, date, 32, "");
    else
        date[0] = 0;
    out->date.Set(date);
    ++index;
    return true;
}

// From src/ThirdParty_Fesl/0x00427400_FUN_00427400.cpp
// Constructs the hub's handler for FESL system transactions and initializes its
// message names.
// FUNCTION: 0x00427400
FeslObject *FUN_00427400(ServiceHubImpl *owner)
{
    return new FeslObject(owner);
}
