// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/TxnPacket.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/TagField.h"
#include <string.h>
#include <stdio.h>
#include "Fesl/GameSummaryService.h"
#include "ServiceHubImpl.h"
#include "Fesl/FeslStatService.h"

namespace Fesl
{
unsigned char g_gsumCommandsInitialized;
const char *g_gsumDomain = "gsum";
const char *g_gsumFinishTimeKey = "finishTime";
LegacyCommand g_gsumCmdGetSessionId = {"", 0, 0};
LegacyCommand g_gsumCmdStartReport = {"", 0, 0};
LegacyCommand g_gsumCmdAddGameSummary = {"", 0, 0};
LegacyCommand g_gsumCmdAddTeamInfo = {"", 0, 0};
LegacyCommand g_gsumCmdAddPlayerInfo = {"", 0, 0};
LegacyCommand g_gsumCmdAddGameEvents = {"", 0, 0};
LegacyCommand g_gsumCmdAddGameData = {"", 0, 0};
LegacyCommand g_gsumCmdAddStats = {"", 0, 0};
LegacyCommand g_gsumCmdAddAchievements = {"", 0, 0};
LegacyCommand g_gsumCmdEndReport = {"", 0, 0};
LegacyCommand g_gsumCmdGetGameHistory = {"", 0, 0};
LegacyCommand g_gsumCmdGetGameSummary = {"", 0, 0};
LegacyCommand g_gsumCmdGetPlayerInfo = {"", 0, 0};
LegacyCommand g_gsumCmdGetTeamInfo = {"", 0, 0};
LegacyCommand g_gsumCmdGetGameData = {"", 0, 0};
LegacyCommand g_gsumCmdGetGameEvents = {"", 0, 0};
} // namespace Fesl

Fesl::LegacyCommand DAT_00BF19E4 = {"", 0, 0};

namespace Fesl
{
LegacyCommand *g_gsumCommandTable[] = {
    &g_gsumCmdGetSessionId,
    &g_gsumCmdStartReport,
    &g_gsumCmdAddGameSummary,
    &g_gsumCmdAddTeamInfo,
    &g_gsumCmdAddPlayerInfo,
    &g_gsumCmdAddGameEvents,
    &g_gsumCmdAddGameData,
    &g_gsumCmdAddStats,
    &g_gsumCmdAddAchievements,
    &g_gsumCmdEndReport,
    &g_gsumCmdGetGameHistory,
    &g_gsumCmdGetGameSummary,
    &g_gsumCmdGetPlayerInfo,
    &g_gsumCmdGetTeamInfo,
    &g_gsumCmdGetGameData,
    &g_gsumCmdGetGameEvents,
    &DAT_00BF19E4,
    0,
};
} // namespace Fesl

static __forceinline bool ReadTxn(Fesl::TxnPacket *fields, char *buffer)
{
    const char *txn = fields->Find("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, buffer, 32, "");
        return true;
    }
    return false;
}

// FUNCTION: 0x004278D0
Fesl::LegacyCommand *Fesl::GameSummaryService::vf04(Fesl::TxnPacket *fields)
{
    char buffer[32];
    if (!ReadTxn(fields, buffer))
        return 0;
    Fesl::LegacyCommand **entry = g_gsumCommandTable;
    while (*entry)
    {
        if (strcmp((*entry)->name, buffer) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x00427980
void Fesl::GameSummaryService::GetSessionId(TxnPacket *self, int numberOfReporters)
{
    const char *value = g_gsumCmdGetSessionId.name;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", value);
    self->SetNumber("numberOfReporters", numberOfReporters);
}

// FUNCTION: 0x004279C0
void Fesl::GameSummaryService::StartReport(TxnPacket *self, const char *sessionId, int type)
{
    const char *txn = g_gsumCmdStartReport.name;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", txn);
    self->SetString("sessionId", sessionId);
    self->SetNumber("type", type);
}

// FUNCTION: 0x00427A10
void Fesl::GameSummaryService::AddGameData(TxnPacket *fields, const char *session, const GameSummaryData *data,
                                           unsigned count)
{
    char key[32];
    const char *txn = g_gsumCmdAddGameData.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    if (count > 0)
    {
        fields->SetString("sessionId", session);
        fields->SetNumber("data.[]", count);
        for (unsigned i = 0; i < count; ++i)
        {
            sprintf(key, "data.%d.key", i);
            fields->SetString(key, data[i].key);
            sprintf(key, "data.%d.size", i);
            fields->SetNumber(key, data[i].size);
            sprintf(key, "data.%d.content", i);
            fields->SetBinaryField(key, data[i].content, data[i].size);
        }
    }
}

// FUNCTION: 0x00427B00
void Fesl::GameSummaryService::EndReport(TxnPacket *self, const char *sessionId)
{
    const char *p = g_gsumCmdEndReport.name;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", p);
    self->SetString("sessionId", sessionId);
}

// FUNCTION: 0x00427B40
void Fesl::GameSummaryService::GetGameSummary(TxnPacket *obj, const char *gameId)
{
    const char *value = g_gsumCmdGetGameSummary.name;
    obj->Clear();
    obj->SetMessageType(0x6773756d);
    obj->SetString("TXN", value);
    obj->SetString("gameId", gameId);
}

// FUNCTION: 0x00427B80
void Fesl::GameSummaryService::GetTeamInfo(TxnPacket *self, const char *gameId, const char *teamId)
{
    const char *txn = g_gsumCmdGetTeamInfo.name;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", txn);
    self->SetString("gameId", gameId);
    self->SetString("teamId", teamId);
}

// FUNCTION: 0x00427BD0
void Fesl::GameSummaryService::GetGameEvents(TxnPacket *self, const char *gameId, int chunkSize)
{
    const char *txn = g_gsumCmdGetGameEvents.name;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", txn);
    self->SetString("gameId", gameId);
    self->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x00427C20
void Fesl::GameSummaryService::GetGameData(TxnPacket *self, const char *gameId, const char *key)
{
    const char *txn = g_gsumCmdGetGameData.name;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", txn);
    self->SetString("gameId", gameId);
    self->SetString("key", key);
}

// FUNCTION: 0x00427C70
void Fesl::GameSummaryService::WriteAttributes(TxnPacket *fields, const char *name, const GameSummaryField *first,
                                               unsigned firstCount, const GameSummaryField *second,
                                               unsigned secondCount)
{
    char key[128];
    const char *prefix = name;
    unsigned count = secondCount;
    TxnPacket *output = fields;

    sprintf(key, "%s.[]", prefix);
    output->SetNumber(key, firstCount + count);
    unsigned i;
    for (i = 0; i < count; ++i)
    {
        sprintf(key, "%s.%d.key", prefix, i);
        output->SetString(key, second[i].key);
        sprintf(key, "%s.%d.value", prefix, i);
        output->SetString(key, second[i].value);
    }
    for (i = 0; i < firstCount; ++i, ++count)
    {
        sprintf(key, "%s.%d.key", prefix, count);
        output->SetString(key, first[i].key);
        sprintf(key, "%s.%d.value", prefix, count);
        output->SetString(key, first[i].value);
    }
}

TransactorImpl *Fesl::GameSummaryService::vf00()
{
    return GetHub()->feslTransactor;
}
