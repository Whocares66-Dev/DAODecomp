// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TxnPacket.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/TagField.h"
#include <string.h>
#include <stdio.h>
#include "Fesl/GameSummaryService.h"
#include "ServiceHubImpl.h"
#include "Fesl/FeslStatService.h"

extern Fesl::LegacyCommand DAT_00BF19E4;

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

// FUNCTION: 0x00422F20
void Fesl::GameSummaryService::FUN_00422F20()
{
    if (!Fesl::g_gsumCommandsInitialized)
    {
        Fesl::g_gsumCmdGetSessionId.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetSessionId.name = "GetSessionId";
        Fesl::g_gsumCmdGetSessionId.code = 0;
        Fesl::g_gsumCmdStartReport.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdStartReport.name = "StartReport";
        Fesl::g_gsumCmdStartReport.code = 0;
        Fesl::g_gsumCmdAddGameSummary.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddGameSummary.name = "AddGameSummary";
        Fesl::g_gsumCmdAddGameSummary.code = 0;
        Fesl::g_gsumCmdAddTeamInfo.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddTeamInfo.name = "AddTeamInfo";
        Fesl::g_gsumCmdAddTeamInfo.code = 0;
        Fesl::g_gsumCmdAddPlayerInfo.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddPlayerInfo.name = "AddPlayerInfo";
        Fesl::g_gsumCmdAddPlayerInfo.code = 0;
        Fesl::g_gsumCmdAddGameEvents.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddGameEvents.name = "AddGameEvents";
        Fesl::g_gsumCmdAddGameEvents.code = 0;
        Fesl::g_gsumCmdAddGameData.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddGameData.name = "AddGameData";
        Fesl::g_gsumCmdAddGameData.code = 0;
        Fesl::g_gsumCmdAddStats.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddStats.name = "AddStats";
        Fesl::g_gsumCmdAddStats.code = 0;
        Fesl::g_gsumCmdAddAchievements.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddAchievements.name = "AddAchievements";
        Fesl::g_gsumCmdAddAchievements.code = 0;
        Fesl::g_gsumCmdEndReport.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdEndReport.name = "EndReport";
        Fesl::g_gsumCmdEndReport.code = 0;
        Fesl::g_gsumCmdGetGameHistory.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetGameHistory.name = "GetGameHistory";
        Fesl::g_gsumCmdGetGameHistory.code = 0;
        Fesl::g_gsumCmdGetGameSummary.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetGameSummary.name = "GetGameSummary";
        Fesl::g_gsumCmdGetGameSummary.code = 0;
        Fesl::g_gsumCmdGetPlayerInfo.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetPlayerInfo.name = "GetPlayerInfo";
        Fesl::g_gsumCmdGetPlayerInfo.code = 0;
        Fesl::g_gsumCmdGetTeamInfo.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetTeamInfo.name = "GetTeamInfo";
        Fesl::g_gsumCmdGetTeamInfo.code = 0;
        Fesl::g_gsumCmdGetGameData.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetGameData.name = "GetGameData";
        Fesl::g_gsumCmdGetGameData.code = 0;
        Fesl::g_gsumCmdGetGameEvents.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetGameEvents.name = "GetGameEvents";
        Fesl::g_gsumCmdGetGameEvents.code = 0;
        DAT_00BF19E4.context = Fesl::g_gsumDomain;
        DAT_00BF19E4.name = "GameSummaryUpdateState";
        DAT_00BF19E4.code = 0;
        Fesl::g_gsumCommandsInitialized = 1;
    }
}

static __forceinline bool ReadTxn(Fesl::TxnPacket *fields, int *buffer)
{
    unsigned char *txn = fields->Find("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, reinterpret_cast<unsigned char *>(buffer), 32, (unsigned char *)"");
        return true;
    }
    return false;
}

// FUNCTION: 0x004278D0
Fesl::LegacyCommand *Fesl::GameSummaryService::vf04(Fesl::TxnPacket *fields)
{
    int buffer[8];
    if (!ReadTxn(fields, buffer))
        return 0;
    Fesl::LegacyCommand **entry = g_gsumCommandTable;
    while (*entry)
    {
        if (strcmp((*entry)->name, reinterpret_cast<char *>(buffer)) == 0)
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
    int storage[8];
    char *key = reinterpret_cast<char *>(storage);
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
    int storage[32];
    char *key = reinterpret_cast<char *>(storage);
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

// FUNCTION: 0x0042C4A0
void Fesl::GameSummaryService::AddGameSummary(TxnPacket *fields, const char *sessionId, const GameInfo *game,
                                              const Attributes *attributes)
{
    const char *txn = g_gsumCmdAddGameSummary.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("sessionId", sessionId);
    fields->SetNumber("ranked", game->ranked != 0);
    fields->SetNumber("clan", game->clan != 0);
    fields->SetNumber("rounds", 1);
    fields->SetNumber("secondsPerRound", game->secondsPerRound);
    fields->SetNumber("gameDuration", game->gameDuration);
    fields->SetString("venueId", game->venueId);
    fields->SetString("gameMode", game->gameMode);
    WriteAttributes(fields, "attributes", attributes->fields, attributes->count, 0, 0);
}

// FUNCTION: 0x0042C580
void Fesl::GameSummaryService::AddTeamInfo(TxnPacket *fields, const char *sessionId, const TeamInfo *team,
                                           const Attributes *attributes)
{
    const char *txn = g_gsumCmdAddTeamInfo.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("sessionId", sessionId);
    fields->SetString("teamId", team->teamId);
    fields->SetNumber("numPlayers", team->numPlayers);
    fields->SetNumber("score", team->score);
    fields->SetNumber("teamPosition", team->teamPosition);
    WriteAttributes(fields, "attributes", attributes->fields, attributes->count, 0, 0);
}

// FUNCTION: 0x0042C620
void Fesl::GameSummaryService::AddPlayerInfo(TxnPacket *fields, const char *sessionId, const PlayerInfo *player,
                                             const Attributes *attributes)
{
    int storage[8];
    int timeStorage[8];
    char *buffer = (char *)storage;
    char *time = (char *)timeStorage;
    GameSummaryField finish;
    const char *txn = g_gsumCmdAddPlayerInfo.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("sessionId", sessionId);
    sprintf(buffer, "%I64d", player->userId);
    fields->SetString("userId", buffer);
    fields->SetString("teamId", player->teamId);
    sprintf(buffer, "%I64d", player->clanId);
    fields->SetString("clanId", buffer);
    fields->SetNumber("host", player->host != 0);
    fields->SetNumber("playNow", player->playNow != 0);
    fields->SetNumber("invite", player->invite != 0);
    fields->SetNumber("playerPosition", player->playerPosition);
    fields->SetNumber("disconnectPoint", 0);
    fields->SetNumber("score", player->score);
    fields->SetNumber("timePlayed", player->finishTime - player->startTime);
    fields->SetString("outcome", player->outcome);
    const char *key = g_gsumFinishTimeKey;
    sprintf(time, "%u", player->finishTime);
    finish.key = key;
    finish.value = time;
    WriteAttributes(fields, "attributes", attributes->fields, attributes->count, &finish, 1);
}

// FUNCTION: 0x0042C7B0
void Fesl::GameSummaryService::AddGameEvents(TxnPacket *fields, const char *sessionId, const Event *events,
                                             const Attributes *attributes, unsigned count)
{
    int storage[16], valueStorage[8], attrStorage[8];
    char *buf = (char *)storage;
    char *value = (char *)valueStorage;
    char *attr = (char *)attrStorage;
    const char *txn = g_gsumCmdAddGameEvents.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("sessionId", sessionId);
    fields->SetNumber("events.[]", count);
    unsigned i = 0;
    if (i < count)
    {
        const Event *event = events;
        do
        {
            sprintf(buf, "events.%d.userId", i);
            sprintf(value, "%I64d", event->userId);
            fields->SetString(buf, value);
            sprintf(buf, "events.%d.eventType", i);
            fields->SetString(buf, event->type);
            sprintf(buf, "events.%d.eventTime", i);
            fields->SetNumber(buf, event->time);
            sprintf(attr, "events.%d.attributes", i);
            WriteAttributes(fields, attr, attributes[i].fields, attributes[i].count, 0, 0);
            ++i;
            ++event;
        } while (i < count);
    }
}

// FUNCTION: 0x0042C910
void Fesl::GameSummaryService::AddStats(TxnPacket *fields, const char *sessionId, const StatOwner *owner,
                                        StatValue *stats, unsigned count)
{
    int storage[8];
    char *buffer = (char *)storage;
    const char *txn = g_gsumCmdAddStats.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("sessionId", sessionId);
    fields->SetNumber("ownerType", owner->type);
    sprintf(buffer, "%I64d", owner->persona);
    fields->SetString("ownerId", buffer);
    FUN_0042C2E0(fields, "", stats, count);
}

// FUNCTION: 0x0042C9B0
void Fesl::GameSummaryService::AddAchievements(TxnPacket *fields, const char *sessionId, const StatOwner *owner,
                                               const char **achievements, unsigned count)
{
    int storage[16];
    char *buffer = (char *)storage;
    const char *txn = g_gsumCmdAddAchievements.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("sessionId", sessionId);
    fields->SetNumber("ownerType", owner->type);
    sprintf(buffer, "%I64d", owner->persona);
    fields->SetString("ownerId", buffer);
    fields->SetNumber("achievements.[]", count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(buffer, "achievements.%d", i);
        fields->SetString(buffer, achievements[i]);
    }
}

// FUNCTION: 0x0042CA80
void Fesl::GameSummaryService::GetGameHistory(TxnPacket *fields, unsigned maxGames, int ranked, int clan,
                                              const char *venueId, const char *gameMode, const HistoryPlayer *players,
                                              unsigned playerCount, const HistoryTeam *teams, unsigned teamCount,
                                              const GameSummaryField *attributes, unsigned attributeCount)
{
    const char *txn = g_gsumCmdGetGameHistory.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetNumber("maxGames", maxGames);
    const char *values[3] = {"no", "yes", "any"};
    fields->SetString("ranked", values[ranked]);
    fields->SetString("clan", values[clan]);
    fields->SetString("venueId", venueId);
    fields->SetString("gameMode", gameMode);
    fields->SetNumber("players.[]", playerCount);
    int valueStorage[8];
    int keyStorage[16];
    char *value = (char *)valueStorage;
    char *key = (char *)keyStorage;
    for (unsigned i = 0; i < playerCount; ++i, ++players)
    {
        sprintf(key, "players.%d.userId", i);
        sprintf(value, "%I64d", players->userId);
        fields->SetString(key, value);
        sprintf(key, "players.%d.clubId", i);
        sprintf(value, "%I64d", players->clubId);
        fields->SetString(key, value);
    }
    fields->SetNumber("teams.[]", teamCount);
    for (unsigned j = 0; j < teamCount; ++j, ++teams)
    {
        sprintf(key, "teams.%d.teamId", j);
        fields->SetString(key, teams->teamId);
        sprintf(key, "teams.%d.clubId", j);
        sprintf(value, "%I64d", teams->clubId);
        fields->SetString(key, value);
    }
    fields->SetNumber("chunkSize", 20);
    WriteAttributes(fields, "attributes", attributes, attributeCount, 0, 0);
}

// FUNCTION: 0x0042CCB0
void Fesl::GameSummaryService::GetPlayerInfo(TxnPacket *fields, const char *gameId, __int64 userId, bool includeStats)
{
    int storage[8];
    char *buffer = (char *)storage;
    const char *txn = g_gsumCmdGetPlayerInfo.name;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("gameId", gameId);
    sprintf(buffer, "%I64d", userId);
    fields->SetString("userId", buffer);
    fields->SetNumber("includeStats", includeStats ? 1 : 0);
}

int Fesl::GameSummaryService::vf00()
{
    return reinterpret_cast<int>(GetHub()->feslTransactor);
}
