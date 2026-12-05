// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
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
// FUNCTION: 0x0042B980
void AchievementService::FUN_0042B980(TxnPacket *fields, const AchievementService::Owner *owners, unsigned count,
                                      const char *name, const char *metadata)
{
    char value[32];
    char countName[64];
    char itemName[64];
    sprintf(countName, "%s.[]", name);
    fields->SetNumber(countName, count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(itemName, "%s.%d", name, i);
        sprintf(value, "%I64d", owners[i].id);
        fields->SetString(itemName, value);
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
    char buf[28];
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
    char buffer[32];
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(buffer, "%I64d", owner->id);
        fields->SetString("ownerId", buffer);
    }
    FUN_00425F90(fields, names, count, "names");
    if (source)
    {
        fields->SetString("sourceType", source->type);
        sprintf(buffer, "%I64d", source->id);
        fields->SetString("sourceId", buffer);
    }
}

// FUNCTION: 0x0042BB70
void AchievementService::GetOwnerAchievements(TxnPacket *fields, const Owner *owners, unsigned ownerCount,
                                              const char **names, unsigned nameCount, unsigned chunkSize)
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
void AchievementService::GetOwnerAchievementsByGroup(TxnPacket *fields, const Owner *owners, unsigned ownerCount,
                                                     const char **names, unsigned nameCount, unsigned chunkSize)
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
void AchievementService::GetAchievementHistories(TxnPacket *fields, const Owner *owner, const char **names,
                                                 unsigned count, DateRange *range, unsigned chunkSize)
{
    char buffer[32];
    const char *txn = g_achiCmdGetAchievementHistories.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(buffer, "%I64d", owner->id);
        fields->SetString("ownerId", buffer);
    }
    FUN_00425F90(fields, names, count, "names");
    if (range)
        FUN_0042BA50(fields, range, "startdate", "enddate");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BD30
void AchievementService::GetAchievementHistoriesByGroup(TxnPacket *fields, const Owner *owner, const char **names,
                                                        unsigned count, DateRange *range, unsigned chunkSize)
{
    char buffer[32];
    const char *txn = g_achiCmdGetAchievementHistoriesByGroup.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(buffer, "%I64d", owner->id);
        fields->SetString("ownerId", buffer);
    }
    FUN_00425F90(fields, names, count, "names");
    if (range)
        FUN_0042BA50(fields, range, "startdate", "enddate");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BDF0
void AchievementService::SetAchievements(TxnPacket *fields, const Owner *owner, const char **names, unsigned count,
                                         const Source *source)
{
    const char *txn = g_achiCmdSetAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_0042BAC0(fields, owner, names, count, source);
}

// FUNCTION: 0x0042BE40
void AchievementService::UnsetAchievements(TxnPacket *fields, const Owner *owner, const char **names, unsigned count,
                                           const Source *source)
{
    const char *txn = g_achiCmdUnsetAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_0042BAC0(fields, owner, names, count, source);
}

// FUNCTION: 0x0042BE90
void AchievementService::SynchAchievements(TxnPacket *fields, const Owner *owner, const char **names, unsigned count)
{
    char buffer[32];
    const char *txn = g_achiCmdSynchAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(buffer, "%I64d", owner->id);
        fields->SetString("ownerId", buffer);
    }
    FUN_00425F90(fields, names, count, "names");
}

// FUNCTION: 0x0042BF20
void AchievementService::EvalAchievements(TxnPacket *fields, const Owner *owner, const char **names, unsigned count)
{
    char buffer[32];
    const char *txn = g_achiCmdEvalAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(buffer, "%I64d", owner->id);
        fields->SetString("ownerId", buffer);
    }
    FUN_00425F90(fields, names, count, "names");
}

// FUNCTION: 0x0042BFB0
void AchievementService::EvalAchievementsByGroup(TxnPacket *fields, const Owner *owner, const char **names,
                                                 unsigned count)
{
    char buffer[32];
    const char *txn = g_achiCmdEvalAchievementsByGroup.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    if (owner)
    {
        fields->SetNumber("ownerType", owner->type);
        sprintf(buffer, "%I64d", owner->id);
        fields->SetString("ownerId", buffer);
    }
    FUN_00425F90(fields, names, count, "names");
}

::TransactorImpl *AchievementService::vf00()
{
    return GetHub()->feslTransactor;
}

} // namespace Fesl
