// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>
#include <string.h>

namespace Fesl
{
char g_achiCommandsInitialized;
const char *g_achiDomain = "achi";
LegacyCommand g_achiCmdGetOwnerAchievements = {"", 0, 0};
LegacyCommand g_achiCmdGetOwnerAchievementsByGroup = {"", 0, 0};
LegacyCommand g_achiCmdGetAchievementDefinitions = {"", 0, 0};
LegacyCommand g_achiCmdGetAchievementDefinitionsByGroup = {"", 0, 0};
LegacyCommand g_achiCmdGetAchievementGroupDefinitions = {"", 0, 0};
LegacyCommand g_achiCmdGetAchievementHistories = {"", 0, 0};
LegacyCommand g_achiCmdGetAchievementHistoriesByGroup = {"", 0, 0};
LegacyCommand g_achiCmdSetAchievements = {"", 0, 0};
LegacyCommand g_achiCmdUnsetAchievements = {"", 0, 0};
LegacyCommand g_achiCmdSynchAchievements = {"", 0, 0};
LegacyCommand g_achiCmdEvalAchievements = {"", 0, 0};
LegacyCommand g_achiCmdEvalAchievementsByGroup = {"", 0, 0};
LegacyCommand g_achiCmdAchievementStatusChange = {"", 0, 0};
LegacyCommand *g_achiCommandTable[] = {
    &g_achiCmdGetOwnerAchievements,
    &g_achiCmdGetOwnerAchievementsByGroup,
    &g_achiCmdGetAchievementDefinitions,
    &g_achiCmdGetAchievementDefinitionsByGroup,
    &g_achiCmdGetAchievementGroupDefinitions,
    &g_achiCmdGetAchievementHistories,
    &g_achiCmdGetAchievementHistoriesByGroup,
    &g_achiCmdSetAchievements,
    &g_achiCmdUnsetAchievements,
    &g_achiCmdSynchAchievements,
    &g_achiCmdEvalAchievements,
    &g_achiCmdEvalAchievementsByGroup,
    &g_achiCmdAchievementStatusChange,
    0,
};
} // namespace Fesl

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdlib.h>
#include "Fesl/AllocatorImpl.h"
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

namespace Fesl
{

} // namespace Fesl

// FUNCTION: 0x00421E40
void Fesl::AchievementService::FUN_00421E40()
{
    if (!g_achiCommandsInitialized)
    {
        g_achiCmdGetOwnerAchievements.context = g_achiDomain;
        g_achiCmdGetOwnerAchievements.name = "GetOwnerAchievements";
        g_achiCmdGetOwnerAchievements.code = 0;
        g_achiCmdGetOwnerAchievementsByGroup.context = g_achiDomain;
        g_achiCmdGetOwnerAchievementsByGroup.name = "GetOwnerAchievementsByGroup";
        g_achiCmdGetOwnerAchievementsByGroup.code = 0;
        g_achiCmdGetAchievementDefinitions.context = g_achiDomain;
        g_achiCmdGetAchievementDefinitions.name = "GetAchievementDefinitions";
        g_achiCmdGetAchievementDefinitions.code = 0;
        g_achiCmdGetAchievementDefinitionsByGroup.context = g_achiDomain;
        g_achiCmdGetAchievementDefinitionsByGroup.name = "GetAchievementDefinitionsByGroup";
        g_achiCmdGetAchievementDefinitionsByGroup.code = 0;
        g_achiCmdGetAchievementGroupDefinitions.context = g_achiDomain;
        g_achiCmdGetAchievementGroupDefinitions.name = "GetAchievementGroupDefinitions";
        g_achiCmdGetAchievementGroupDefinitions.code = 0;
        g_achiCmdGetAchievementHistories.context = g_achiDomain;
        g_achiCmdGetAchievementHistories.name = "GetAchievementHistories";
        g_achiCmdGetAchievementHistories.code = 0;
        g_achiCmdGetAchievementHistoriesByGroup.context = g_achiDomain;
        g_achiCmdGetAchievementHistoriesByGroup.name = "GetAchievementHistoriesByGroup";
        g_achiCmdGetAchievementHistoriesByGroup.code = 0;
        g_achiCmdSetAchievements.context = g_achiDomain;
        g_achiCmdSetAchievements.name = "SetAchievements";
        g_achiCmdSetAchievements.code = 0;
        g_achiCmdUnsetAchievements.context = g_achiDomain;
        g_achiCmdUnsetAchievements.name = "UnsetAchievements";
        g_achiCmdUnsetAchievements.code = 0;
        g_achiCmdSynchAchievements.context = g_achiDomain;
        g_achiCmdSynchAchievements.name = "SynchAchievements";
        g_achiCmdSynchAchievements.code = 0;
        g_achiCmdEvalAchievements.context = g_achiDomain;
        g_achiCmdEvalAchievements.name = "EvalAchievements";
        g_achiCmdEvalAchievements.code = 0;
        g_achiCmdEvalAchievementsByGroup.context = g_achiDomain;
        g_achiCmdEvalAchievementsByGroup.name = "EvalAchievementsByGroup";
        g_achiCmdEvalAchievementsByGroup.code = 0;
        g_achiCmdAchievementStatusChange.context = g_achiDomain;
        g_achiCmdAchievementStatusChange.name = "AchievementStatusChange";
        g_achiCmdAchievementStatusChange.code = 0;
        g_achiCommandsInitialized = 1;
    }
}

namespace Fesl
{
static __forceinline bool ReadTxn(TxnPacket *fields, int *buffer)
{
    unsigned char *txn = fields->Find("TXN");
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
    LegacyCommand **entry = g_achiCommandTable;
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
    fields->SetNumber(reinterpret_cast<char *>(key), count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(reinterpret_cast<char *>(item), "%s.%d", name, i);
        fields->SetString(reinterpret_cast<char *>(item), values[i]);
    }
}

// FUNCTION: 0x00426020
void AchievementService::FUN_00426020(TxnPacket *fields, const char **names, unsigned count, int chunkSize)
{
    const char *txn = g_achiCmdGetAchievementDefinitions.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_00425F90(fields, names, count, "names");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x00426080
void AchievementService::FUN_00426080(TxnPacket *fields, const char **names, unsigned count, int chunkSize)
{
    const char *txn = g_achiCmdGetAchievementDefinitionsByGroup.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_00425F90(fields, names, count, "names");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x004260E0
void AchievementService::FUN_004260E0(TxnPacket *fields, const char **names, unsigned count, int chunkSize)
{
    const char *txn = g_achiCmdGetAchievementGroupDefinitions.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_00425F90(fields, names, count, "names");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x0042B980
void AchievementService::FUN_0042B980(TxnPacket *fields, const AchievementService::Owner *owners, unsigned count,
                                      const char *name, const char *metadata)
{
    int value[8];
    int countName[16];
    int itemName[16];
    sprintf(reinterpret_cast<char *>(countName), "%s.[]", name);
    fields->SetNumber(reinterpret_cast<char *>(countName), count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(reinterpret_cast<char *>(itemName), "%s.%d", name, i);
        sprintf(reinterpret_cast<char *>(value), "%I64d", owners[i].id);
        fields->SetString(reinterpret_cast<char *>(itemName), reinterpret_cast<char *>(value));
    }
    if (count > 0)
        fields->SetNumber(metadata, owners->type);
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
    fields->SetString(startKey, buf);
    buf[0] = 0;
    range->end.ToString(buf, 25);
    fields->SetString(endKey, buf);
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
        fields->SetNumber("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->SetString("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
    if (source)
    {
        fields->SetString("sourceType", source->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", source->id);
        fields->SetString("sourceId", reinterpret_cast<char *>(buffer));
    }
}

// FUNCTION: 0x0042BB70
void AchievementService::FUN_0042BB70(TxnPacket *fields, const Owner *owners, unsigned ownerCount, const char **names,
                                      unsigned nameCount, unsigned chunkSize)
{
    const char *txn = g_achiCmdGetOwnerAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_0042B980(fields, owners, ownerCount, "ownerIds", "ownerType");
    FUN_00425F90(fields, names, nameCount, "names");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BBF0
void AchievementService::FUN_0042BBF0(TxnPacket *fields, const Owner *owners, unsigned ownerCount, const char **names,
                                      unsigned nameCount, unsigned chunkSize)
{
    const char *txn = g_achiCmdGetOwnerAchievementsByGroup.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_0042B980(fields, owners, ownerCount, "ownerIds", "ownerType");
    FUN_00425F90(fields, names, nameCount, "names");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BC70
void AchievementService::FUN_0042BC70(TxnPacket *fields, const Owner *owner, const char **names, unsigned count,
                                      DateRange *range, unsigned chunkSize)
{
    int buffer[8];
    const char *txn = g_achiCmdGetAchievementHistories.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->SetString("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
    if (range)
        FUN_0042BA50(fields, range, "startdate", "enddate");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BD30
void AchievementService::FUN_0042BD30(TxnPacket *fields, const Owner *owner, const char **names, unsigned count,
                                      DateRange *range, unsigned chunkSize)
{
    int buffer[8];
    const char *txn = g_achiCmdGetAchievementHistoriesByGroup.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->SetString("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
    if (range)
        FUN_0042BA50(fields, range, "startdate", "enddate");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BDF0
void AchievementService::FUN_0042BDF0(TxnPacket *fields, const Owner *owner, const char **names, unsigned count,
                                      const Source *source)
{
    const char *txn = g_achiCmdSetAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_0042BAC0(fields, owner, names, count, source);
}

// FUNCTION: 0x0042BE40
void AchievementService::FUN_0042BE40(TxnPacket *fields, const Owner *owner, const char **names, unsigned count,
                                      const Source *source)
{
    const char *txn = g_achiCmdUnsetAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_0042BAC0(fields, owner, names, count, source);
}

// FUNCTION: 0x0042BE90
void AchievementService::FUN_0042BE90(TxnPacket *fields, const Owner *owner, const char **names, unsigned count)
{
    int buffer[8];
    const char *txn = g_achiCmdSynchAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->SetString("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
}

// FUNCTION: 0x0042BF20
void AchievementService::FUN_0042BF20(TxnPacket *fields, const Owner *owner, const char **names, unsigned count)
{
    int buffer[8];
    const char *txn = g_achiCmdEvalAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->SetString("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
}

// FUNCTION: 0x0042BFB0
void AchievementService::EvalAchievementsByGroup(TxnPacket *fields, const Owner *owner, const char **names,
                                                 unsigned count)
{
    int buffer[8];
    const char *txn = g_achiCmdEvalAchievementsByGroup.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->SetString("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
}

} // namespace Fesl
