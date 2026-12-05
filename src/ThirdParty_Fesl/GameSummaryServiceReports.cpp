// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/TxnPacket.h"
#include "Fesl/LegacyCommand.h"
#include <stdio.h>
#include "Fesl/GameSummaryService.h"
#include "Fesl/FeslStatService.h"

namespace Fesl
{
extern const char *g_gsumFinishTimeKey;
extern LegacyCommand g_gsumCmdAddGameSummary;
extern LegacyCommand g_gsumCmdAddTeamInfo;
extern LegacyCommand g_gsumCmdAddPlayerInfo;
extern LegacyCommand g_gsumCmdAddGameEvents;
extern LegacyCommand g_gsumCmdAddStats;
extern LegacyCommand g_gsumCmdAddAchievements;
extern LegacyCommand g_gsumCmdGetGameHistory;
extern LegacyCommand g_gsumCmdGetPlayerInfo;
} // namespace Fesl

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
