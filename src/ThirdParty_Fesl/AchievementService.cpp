// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AchievementService.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>
#include <string.h>

extern Fesl::LegacyCommand *PTR_PTR_00bf1094[];

extern const char DAT_00AE31D8[];

extern const char DAT_00AE3810[];

extern const char DAT_00AE3600[];

extern char DAT_00C1D9ED;

extern void *DAT_00BF1080;

extern void *DAT_00BF1600;

extern const char *DAT_00BF1604;

extern int DAT_00BF1608;

extern void *DAT_00BF160C;

extern const char *DAT_00BF1610;

extern int DAT_00BF1614;

extern void *DAT_00BF1618;

extern const char *DAT_00BF161C;

extern int DAT_00BF1620;

extern void *DAT_00BF1624;

extern const char *DAT_00BF1628;

extern int DAT_00BF162C;

extern void *DAT_00BF1630;

extern const char *DAT_00BF1634;

extern int DAT_00BF1638;

extern void *DAT_00BF163C;

extern const char *DAT_00BF1640;

extern int DAT_00BF1644;

extern void *DAT_00BF1648;

extern const char *DAT_00BF164C;

extern int DAT_00BF1650;

extern void *DAT_00BF1654;

extern const char *DAT_00BF1658;

extern int DAT_00BF165C;

extern void *DAT_00BF1660;

extern const char *DAT_00BF1664;

extern int DAT_00BF1668;

extern void *DAT_00BF166C;

extern const char *DAT_00BF1670;

extern int DAT_00BF1674;

extern void *DAT_00BF1678;

extern const char *DAT_00BF167C;

extern int DAT_00BF1680;

extern void *DAT_00BF1684;

extern const char *DAT_00BF1688;

extern int DAT_00BF168C;

extern void *DAT_00BF1690;

extern const char *DAT_00BF1694;

extern int DAT_00BF1698;

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdlib.h>
#include "Fesl/Allocator.h"

struct Entry
{
    int pad[2];
    int key;
    Entry *next;
};

struct Query
{
    int pad[6];
    int key;
};

extern Entry *DAT_00BF13B0;

struct FeslObject
{
    void FUN_0041FE20();
    void FUN_00424580(const char *, int);
    int pad0[6];
    int unk18;
    int pad1[3];
    int unk28;
};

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

extern Fesl::Allocator *DAT_00C1D9E0;

extern Context *DAT_00C1D9E4;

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

class FeslBuf
{
  public:
    char pad[0x18];
    int unk18;
    void Reset();
    void FUN_00424580(const char *, unsigned);
    void FUN_00424690(const char *, const char *);
};

extern const char *DAT_00bf14a8;

// Builds an account request with credentials and a MAC address.

extern char *DAT_00BF14D8;

// Stand-in for the object: a stored tag at +0x18 and two methods it calls.
struct FeslTxnObj
{
    char pad0[0x18];
    unsigned int tag;
    void FUN_0041FE20();
    void FUN_00424690(const char *name, char *value);
};

// Starts a "TXN" transaction on the object: stamps the tag and calls the
// initializer.

struct FUN_0042AA60_Object
{
    int pad0[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char *, const char *);
};

extern char *DAT_00BF152C;

extern char *DAT_00BF1580;

typedef struct
{
    int unk0[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char *, const char *);
    void FUN_004247C0(const char *, int, int);
} FeslRequest;

// Initializes a request with ticket, machine and optional terms version fields.

struct Unnamed
{
    char pad0[0x18];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char *, const char *);
    void FUN_00424580(const char *, int);
};

extern const char *DAT_00bf15b0;

// Initializes a request with screen-name search parameters.

struct FUN_0042B330_Object
{
    void FUN_0041FE20();
    void FUN_00424690(const char *, int);
};

extern char *DAT_00BF15BC;

struct Target
{
    void FUN_00424630(char *text, int a, int b);
};

extern const char DAT_00AE1A84[];

struct FeslThing
{
    int pad0[2];
    int pad08[16];
    Target *target;
    void FUN_0042B920(const char *a, int b, int c);
};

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

// FUNCTION: 0x00421E40
void Fesl::AchievementService::FUN_00421E40()
{
    if (!DAT_00C1D9ED)
    {
        DAT_00BF1600 = DAT_00BF1080;
        DAT_00BF1604 = "GetOwnerAchievements";
        DAT_00BF1608 = 0;
        DAT_00BF160C = DAT_00BF1080;
        DAT_00BF1610 = "GetOwnerAchievementsByGroup";
        DAT_00BF1614 = 0;
        DAT_00BF1618 = DAT_00BF1080;
        DAT_00BF161C = "GetAchievementDefinitions";
        DAT_00BF1620 = 0;
        DAT_00BF1624 = DAT_00BF1080;
        DAT_00BF1628 = "GetAchievementDefinitionsByGroup";
        DAT_00BF162C = 0;
        DAT_00BF1630 = DAT_00BF1080;
        DAT_00BF1634 = "GetAchievementGroupDefinitions";
        DAT_00BF1638 = 0;
        DAT_00BF163C = DAT_00BF1080;
        DAT_00BF1640 = "GetAchievementHistories";
        DAT_00BF1644 = 0;
        DAT_00BF1648 = DAT_00BF1080;
        DAT_00BF164C = "GetAchievementHistoriesByGroup";
        DAT_00BF1650 = 0;
        DAT_00BF1654 = DAT_00BF1080;
        DAT_00BF1658 = "SetAchievements";
        DAT_00BF165C = 0;
        DAT_00BF1660 = DAT_00BF1080;
        DAT_00BF1664 = "UnsetAchievements";
        DAT_00BF1668 = 0;
        DAT_00BF166C = DAT_00BF1080;
        DAT_00BF1670 = "SynchAchievements";
        DAT_00BF1674 = 0;
        DAT_00BF1678 = DAT_00BF1080;
        DAT_00BF167C = "EvalAchievements";
        DAT_00BF1680 = 0;
        DAT_00BF1684 = DAT_00BF1080;
        DAT_00BF1688 = "EvalAchievementsByGroup";
        DAT_00BF168C = 0;
        DAT_00BF1690 = DAT_00BF1080;
        DAT_00BF1694 = "AchievementStatusChange";
        DAT_00BF1698 = 0;
        DAT_00C1D9ED = 1;
    }
}

namespace Fesl
{
static __forceinline bool ReadTxn(TxnPacket *fields, int *buffer)
{
    unsigned char *txn = fields->FUN_0041FC40("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, reinterpret_cast<unsigned char *>(buffer), 32, (unsigned char *)"");
        return true;
    }
    return false;
}

// FUNCTION: 0x00425EE0
LegacyCommand *AchievementService::vf04(TxnPacket *fields)
{
    int buffer[8];
    if (!ReadTxn(fields, buffer))
        return 0;
    LegacyCommand **entry = PTR_PTR_00bf1094;
    while (*entry)
    {
        if (strcmp((*entry)->name, reinterpret_cast<char *>(buffer)) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x00425F90
void AchievementService::FUN_00425F90(TxnPacket *fields, const char **values, unsigned count, const char *name)
{
    int key[16];
    int item[16];
    sprintf(reinterpret_cast<char *>(key), "%s.[]", name);
    fields->FUN_00424580(reinterpret_cast<char *>(key), count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(reinterpret_cast<char *>(item), "%s.%d", name, i);
        fields->FUN_00424690(reinterpret_cast<char *>(item), values[i]);
    }
}

// FUNCTION: 0x00426020
void AchievementService::FUN_00426020(TxnPacket *fields, const char **names, unsigned count, int chunkSize)
{
    const char *txn = DAT_00BF161C;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690(DAT_00AE31D8, txn);
    FUN_00425F90(fields, names, count, DAT_00AE3810);
    fields->FUN_00424580(DAT_00AE3600, chunkSize);
}

// FUNCTION: 0x00426080
void AchievementService::FUN_00426080(TxnPacket *fields, const char **names, unsigned count, int chunkSize)
{
    const char *txn = DAT_00BF1628;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690(DAT_00AE31D8, txn);
    FUN_00425F90(fields, names, count, DAT_00AE3810);
    fields->FUN_00424580(DAT_00AE3600, chunkSize);
}

// FUNCTION: 0x004260E0
void AchievementService::FUN_004260E0(TxnPacket *fields, const char **names, unsigned count, int chunkSize)
{
    const char *txn = DAT_00BF1634;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690(DAT_00AE31D8, txn);
    FUN_00425F90(fields, names, count, DAT_00AE3810);
    fields->FUN_00424580(DAT_00AE3600, chunkSize);
}

// FUNCTION: 0x0042B980
void AchievementService::FUN_0042B980(TxnPacket *fields, const AchievementService::Owner *owners, unsigned count,
                                      const char *name, const char *metadata)
{
    int value[8];
    int countName[16];
    int itemName[16];
    sprintf(reinterpret_cast<char *>(countName), "%s.[]", name);
    fields->FUN_00424580(reinterpret_cast<char *>(countName), count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(reinterpret_cast<char *>(itemName), "%s.%d", name, i);
        sprintf(reinterpret_cast<char *>(value), "%I64d", owners[i].id);
        fields->FUN_00424690(reinterpret_cast<char *>(itemName), reinterpret_cast<char *>(value));
    }
    if (count > 0)
        fields->FUN_00424580(metadata, owners->type);
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x0042BA50_FUN_0042BA50.cpp
// FUNCTION: 0x0042BA50
void Fesl::AchievementService::FUN_0042BA50(TxnPacket *fields, DateRange *range, const char *startKey,
                                            const char *endKey)
{
    int storage[7];
    char *buf = (char *)storage;
    buf[0] = 0;
    range->start.ToString(buf, 25);
    fields->FUN_00424690(startKey, buf);
    buf[0] = 0;
    range->end.ToString(buf, 25);
    fields->FUN_00424690(endKey, buf);
}

namespace Fesl
{
// FUNCTION: 0x0042BAC0
void AchievementService::FUN_0042BAC0(TxnPacket *fields, const AchievementService::Owner *owner, const char **names,
                                      unsigned count, const AchievementService::Source *source)
{
    int buffer[8];
    if (owner)
    {
        fields->FUN_00424580("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->FUN_00424690("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
    if (source)
    {
        fields->FUN_00424690("sourceType", source->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", source->id);
        fields->FUN_00424690("sourceId", reinterpret_cast<char *>(buffer));
    }
}

// FUNCTION: 0x0042BB70
void AchievementService::FUN_0042BB70(TxnPacket *fields, const Owner *owners, unsigned ownerCount, const char **names,
                                      unsigned nameCount, unsigned chunkSize)
{
    const char *txn = DAT_00BF1604;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    FUN_0042B980(fields, owners, ownerCount, "ownerIds", "ownerType");
    FUN_00425F90(fields, names, nameCount, "names");
    fields->FUN_00424580("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BBF0
void AchievementService::FUN_0042BBF0(TxnPacket *fields, const Owner *owners, unsigned ownerCount, const char **names,
                                      unsigned nameCount, unsigned chunkSize)
{
    const char *txn = DAT_00BF1610;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    FUN_0042B980(fields, owners, ownerCount, "ownerIds", "ownerType");
    FUN_00425F90(fields, names, nameCount, "names");
    fields->FUN_00424580("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BC70
void AchievementService::FUN_0042BC70(TxnPacket *fields, const Owner *owner, const char **names, unsigned count,
                                      DateRange *range, unsigned chunkSize)
{
    int buffer[8];
    const char *txn = DAT_00BF1640;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    if (owner)
    {
        fields->FUN_00424580("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->FUN_00424690("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
    if (range)
        FUN_0042BA50(fields, range, "startdate", "enddate");
    fields->FUN_00424580("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BD30
void AchievementService::FUN_0042BD30(TxnPacket *fields, const Owner *owner, const char **names, unsigned count,
                                      DateRange *range, unsigned chunkSize)
{
    int buffer[8];
    const char *txn = DAT_00BF164C;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    if (owner)
    {
        fields->FUN_00424580("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->FUN_00424690("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
    if (range)
        FUN_0042BA50(fields, range, "startdate", "enddate");
    fields->FUN_00424580("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BDF0
void AchievementService::FUN_0042BDF0(TxnPacket *fields, const Owner *owner, const char **names, unsigned count,
                                      const Source *source)
{
    const char *txn = DAT_00BF1658;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    FUN_0042BAC0(fields, owner, names, count, source);
}

// FUNCTION: 0x0042BE40
void AchievementService::FUN_0042BE40(TxnPacket *fields, const Owner *owner, const char **names, unsigned count,
                                      const Source *source)
{
    const char *txn = DAT_00BF1664;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    FUN_0042BAC0(fields, owner, names, count, source);
}

// FUNCTION: 0x0042BE90
void AchievementService::FUN_0042BE90(TxnPacket *fields, const Owner *owner, const char **names, unsigned count)
{
    int buffer[8];
    const char *txn = DAT_00BF1670;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    if (owner)
    {
        fields->FUN_00424580("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->FUN_00424690("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
}

// FUNCTION: 0x0042BF20
void AchievementService::FUN_0042BF20(TxnPacket *fields, const Owner *owner, const char **names, unsigned count)
{
    int buffer[8];
    const char *txn = DAT_00BF167C;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    if (owner)
    {
        fields->FUN_00424580("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->FUN_00424690("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
}

// FUNCTION: 0x0042BFB0
void AchievementService::FUN_0042BFB0(TxnPacket *fields, const Owner *owner, const char **names, unsigned count)
{
    int buffer[8];
    const char *txn = DAT_00BF1688;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    if (owner)
    {
        fields->FUN_00424580("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->FUN_00424690("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
}

} // namespace Fesl

const char DAT_00AE31D8[] = "TXN";

const char DAT_00AE3810[] = "names";

const char DAT_00AE3600[] = "chunkSize";

char DAT_00C1D9ED;

void *DAT_00BF1080 = (void *)"achi";

void *DAT_00BF1600 = (void *)"";

const char *DAT_00BF1604;

int DAT_00BF1608;

void *DAT_00BF160C = (void *)"";

const char *DAT_00BF1610;

int DAT_00BF1614;

void *DAT_00BF1618 = (void *)"";

const char *DAT_00BF161C;

int DAT_00BF1620;

void *DAT_00BF1624 = (void *)"";

const char *DAT_00BF1628;

int DAT_00BF162C;

void *DAT_00BF1630 = (void *)"";

const char *DAT_00BF1634;

int DAT_00BF1638;

void *DAT_00BF163C = (void *)"";

const char *DAT_00BF1640;

int DAT_00BF1644;

void *DAT_00BF1648 = (void *)"";

const char *DAT_00BF164C;

int DAT_00BF1650;

void *DAT_00BF1654 = (void *)"";

const char *DAT_00BF1658;

int DAT_00BF165C;

void *DAT_00BF1660 = (void *)"";

const char *DAT_00BF1664;

int DAT_00BF1668;

void *DAT_00BF166C = (void *)"";

const char *DAT_00BF1670;

int DAT_00BF1674;

void *DAT_00BF1678 = (void *)"";

const char *DAT_00BF167C;

int DAT_00BF1680;

void *DAT_00BF1684 = (void *)"";

const char *DAT_00BF1688;

int DAT_00BF168C;

const char *DAT_00BF1694;

int DAT_00BF1698;
