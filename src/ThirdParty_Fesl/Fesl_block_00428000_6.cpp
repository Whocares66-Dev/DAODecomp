// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include <stdlib.h>
#include <stdio.h>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/TxnPacket.h"
extern const char *DAT_00bf14d8;
extern const char *DAT_00bf152c;
extern const char *DAT_00bf15bc;
extern const char *DAT_00bf1580;

struct Entry
{
    int pad[2];
    int key;
    Entry *next;
};
extern Entry *DAT_00BF13B0;

extern "C" int __cdecl printf(const char *, ...);
struct Context;
struct Object
{
    Object *FUN_00428A90(Context *);
};
struct Context
{
    char pad[0xd4];
    Object *unkD4;
};
static __forceinline Object *Make(Context *context)
{
    void *p;
    if (DAT_00C1D9E0)
        p = DAT_00C1D9E0->vf07_Allocate(0x1c, 0);
    else
        p = malloc(0x1c);
    if (p)
        return ((Object *)p)->FUN_00428A90(context);
    return 0;
}
// Allocates and initializes the object held at offset 0xd4.

extern const char *DAT_00bf14a8;
// Builds an account request with credentials and a MAC address.

// Starts a "TXN" transaction on the object: stamps the tag and calls the
// initializer.

typedef struct
{
    int unk0[6];
    int unk18;
    void Clear();
    void SetString(const char *, const char *);
    void SetBinary(const char *, int, int);
} FeslRequest;
// Initializes a request with ticket, machine and optional terms version fields.

extern const char *DAT_00bf15b0;
// Initializes a request with screen-name search parameters.

extern const char DAT_00AE1A84[];

namespace Fesl
{

class FeslBase1_0042B840
{
  public:
    virtual ~FeslBase1_0042B840()
    {
    }
};

class FeslBase2_0042B840
{
  public:
    virtual ~FeslBase2_0042B840()
    {
    }
};

class FeslUnknown_0042B840 : public FeslBase1_0042B840, public FeslBase2_0042B840
{
  public:
    FeslUnknown_0042B840();

    static void operator delete(void *p)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};
} // namespace Fesl

// From src/ThirdParty_Fesl/0x00429B90_FUN_00429B90.cpp
// FUNCTION: 0x00429B90
void FUN_00429B90()
{
    Context *context = reinterpret_cast<Context *>(DAT_00C1D9E4);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    reinterpret_cast<Context *>(DAT_00C1D9E4)->unkD4 = Make(context);
}

// From src/ThirdParty_Fesl/0x0042B840_FUN_0042B840.cpp
// Scalar deleting destructor of FeslUnknown_0042B840 (two bases with vftable
// 0x00AE4B7C, FESL operator delete).
// FUNCTION: 0x0042B840 Fesl::FeslUnknown_0042B840::`scalar deleting destructor'
namespace Fesl
{
FeslUnknown_0042B840::FeslUnknown_0042B840()
{
}

} // namespace Fesl
