// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/AchievementService.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>
#include <string.h>

namespace Fesl
{
extern LegacyCommand g_achiCmdGetAchievementDefinitions;
extern LegacyCommand g_achiCmdGetAchievementDefinitionsByGroup;
extern LegacyCommand g_achiCmdGetAchievementGroupDefinitions;
extern LegacyCommand *g_achiCommandTable[];

static __forceinline bool ReadTxn(TxnPacket *fields, char *buffer)
{
    const char *txn = fields->Find("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, buffer, 32, "");
        return true;
    }
    return false;
}

// FUNCTION: 0x00425EE0
LegacyCommand *AchievementService::vf04(TxnPacket *fields)
{
    char buffer[32];
    if (!ReadTxn(fields, buffer))
        return 0;
    LegacyCommand **entry = g_achiCommandTable;
    while (*entry)
    {
        if (strcmp((*entry)->name, buffer) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x00425F90
void AchievementService::FUN_00425F90(TxnPacket *fields, const char **values, unsigned count, const char *name)
{
    char key[64];
    char item[64];
    sprintf(key, "%s.[]", name);
    fields->SetNumber(key, count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(item, "%s.%d", name, i);
        fields->SetString(item, values[i]);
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
void AchievementService::GetAchievementDefinitionsByGroup(TxnPacket *fields, const char **names, unsigned count,
                                                          int chunkSize)
{
    const char *txn = g_achiCmdGetAchievementDefinitionsByGroup.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_00425F90(fields, names, count, "names");
    fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x004260E0
void AchievementService::GetAchievementGroupDefinitions(TxnPacket *fields, const char **names, unsigned count,
                                                        int chunkSize)
{
    const char *txn = g_achiCmdGetAchievementGroupDefinitions.name;
    fields->Clear();
    fields->SetMessageType(0x61636869);
    fields->SetString("TXN", txn);
    FUN_00425F90(fields, names, count, "names");
    fields->SetNumber("chunkSize", chunkSize);
}
} // namespace Fesl
