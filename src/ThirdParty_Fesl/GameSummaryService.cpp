// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TxnPacket.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/TagField.h"
#include <string.h>
#include <stdio.h>
#include "Fesl/GameSummaryService.h"
#include "Fesl/FeslStatService.h"

extern unsigned char DAT_00C1D9FA;
extern void *DAT_00BF12A8;
extern void *DAT_00BF1924;
extern const char *DAT_00BF1928;
extern int DAT_00BF192C;
extern void *DAT_00BF1930;
extern const char *DAT_00BF1934;
extern int DAT_00BF1938;
extern void *DAT_00BF193C;
extern const char *DAT_00BF1940;
extern int DAT_00BF1944;
extern void *DAT_00BF1948;
extern const char *DAT_00BF194C;
extern int DAT_00BF1950;
extern void *DAT_00BF1954;
extern const char *DAT_00BF1958;
extern int DAT_00BF195C;
extern void *DAT_00BF1960;
extern const char *DAT_00BF1964;
extern int DAT_00BF1968;
extern void *DAT_00BF196C;
extern const char *DAT_00BF1970;
extern int DAT_00BF1974;
extern void *DAT_00BF1978;
extern const char *DAT_00BF197C;
extern int DAT_00BF1980;
extern void *DAT_00BF1984;
extern const char *DAT_00BF1988;
extern int DAT_00BF198C;
extern void *DAT_00BF1990;
extern const char *DAT_00BF1994;
extern int DAT_00BF1998;
extern void *DAT_00BF199C;
extern const char *DAT_00BF19A0;
extern int DAT_00BF19A4;
extern void *DAT_00BF19A8;
extern const char *DAT_00BF19AC;
extern int DAT_00BF19B0;
extern void *DAT_00BF19B4;
extern const char *DAT_00BF19B8;
extern int DAT_00BF19BC;
extern void *DAT_00BF19C0;
extern const char *DAT_00BF19C4;
extern int DAT_00BF19C8;
extern void *DAT_00BF19CC;
extern const char *DAT_00BF19D0;
extern int DAT_00BF19D4;
extern void *DAT_00BF19D8;
extern const char *DAT_00BF19DC;
extern int DAT_00BF19E0;
extern void *DAT_00BF19E4;
extern const char *DAT_00BF19E8;
extern int DAT_00BF19EC;
extern const char *DAT_00BF12AC;

extern const char DAT_00AE31D8[];
extern const char DAT_00AE3C24[];
extern Fesl::LegacyCommand *DAT_00BF12B0[];
extern const char DAT_00AE3108[];
extern const char DAT_00AE2F38[];
extern const char DAT_00AE319C[];
extern const char DAT_00AE3C6C[];

// FUNCTION: 0x00422F20
void FUN_00422F20()
{
    if (!DAT_00C1D9FA)
    {
        DAT_00BF1924 = DAT_00BF12A8;
        DAT_00BF1928 = "GetSessionId";
        DAT_00BF192C = 0;
        DAT_00BF1930 = DAT_00BF12A8;
        DAT_00BF1934 = "StartReport";
        DAT_00BF1938 = 0;
        DAT_00BF193C = DAT_00BF12A8;
        DAT_00BF1940 = "AddGameSummary";
        DAT_00BF1944 = 0;
        DAT_00BF1948 = DAT_00BF12A8;
        DAT_00BF194C = "AddTeamInfo";
        DAT_00BF1950 = 0;
        DAT_00BF1954 = DAT_00BF12A8;
        DAT_00BF1958 = "AddPlayerInfo";
        DAT_00BF195C = 0;
        DAT_00BF1960 = DAT_00BF12A8;
        DAT_00BF1964 = "AddGameEvents";
        DAT_00BF1968 = 0;
        DAT_00BF196C = DAT_00BF12A8;
        DAT_00BF1970 = "AddGameData";
        DAT_00BF1974 = 0;
        DAT_00BF1978 = DAT_00BF12A8;
        DAT_00BF197C = "AddStats";
        DAT_00BF1980 = 0;
        DAT_00BF1984 = DAT_00BF12A8;
        DAT_00BF1988 = "AddAchievements";
        DAT_00BF198C = 0;
        DAT_00BF1990 = DAT_00BF12A8;
        DAT_00BF1994 = "EndReport";
        DAT_00BF1998 = 0;
        DAT_00BF199C = DAT_00BF12A8;
        DAT_00BF19A0 = "GetGameHistory";
        DAT_00BF19A4 = 0;
        DAT_00BF19A8 = DAT_00BF12A8;
        DAT_00BF19AC = "GetGameSummary";
        DAT_00BF19B0 = 0;
        DAT_00BF19B4 = DAT_00BF12A8;
        DAT_00BF19B8 = "GetPlayerInfo";
        DAT_00BF19BC = 0;
        DAT_00BF19C0 = DAT_00BF12A8;
        DAT_00BF19C4 = "GetTeamInfo";
        DAT_00BF19C8 = 0;
        DAT_00BF19CC = DAT_00BF12A8;
        DAT_00BF19D0 = "GetGameData";
        DAT_00BF19D4 = 0;
        DAT_00BF19D8 = DAT_00BF12A8;
        DAT_00BF19DC = "GetGameEvents";
        DAT_00BF19E0 = 0;
        DAT_00BF19E4 = DAT_00BF12A8;
        DAT_00BF19E8 = "GameSummaryUpdateState";
        DAT_00BF19EC = 0;
        DAT_00C1D9FA = 1;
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
    Fesl::LegacyCommand **entry = DAT_00BF12B0;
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
    const char *value = DAT_00BF1928;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString(DAT_00AE31D8, value);
    self->SetNumber(DAT_00AE3C24, numberOfReporters);
}

// FUNCTION: 0x004279C0
void Fesl::GameSummaryService::StartReport(TxnPacket *self, const char *sessionId, int type)
{
    const char *txn = DAT_00BF1934;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString(DAT_00AE31D8, txn);
    self->SetString(DAT_00AE3108, sessionId);
    self->SetNumber(DAT_00AE2F38, type);
}

// FUNCTION: 0x00427A10
void Fesl::GameSummaryService::AddGameData(TxnPacket *fields, const char *session, const GameSummaryData *data,
                                           unsigned count)
{
    int storage[8];
    char *key = reinterpret_cast<char *>(storage);
    const char *txn = DAT_00BF1970;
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
            fields->FUN_004249C0(key, data[i].content, data[i].size);
        }
    }
}

// FUNCTION: 0x00427B00
void Fesl::GameSummaryService::EndReport(TxnPacket *self, const char *sessionId)
{
    const char *p = DAT_00BF1994;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString(DAT_00AE31D8, p);
    self->SetString(DAT_00AE3108, sessionId);
}

// FUNCTION: 0x00427B40
void Fesl::GameSummaryService::GetGameSummary(TxnPacket *obj, const char *gameId)
{
    const char *value = DAT_00BF19AC;
    obj->Clear();
    obj->SetMessageType(0x6773756d);
    obj->SetString("TXN", value);
    obj->SetString("gameId", gameId);
}

// FUNCTION: 0x00427B80
void Fesl::GameSummaryService::GetTeamInfo(TxnPacket *self, const char *gameId, const char *teamId)
{
    const char *txn = DAT_00BF19C4;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", txn);
    self->SetString("gameId", gameId);
    self->SetString("teamId", teamId);
}

// FUNCTION: 0x00427BD0
void Fesl::GameSummaryService::GetGameEvents(TxnPacket *self, const char *gameId, int chunkSize)
{
    const char *txn = DAT_00BF19DC;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString("TXN", txn);
    self->SetString("gameId", gameId);
    self->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x00427C20
void Fesl::GameSummaryService::GetGameData(TxnPacket *self, const char *gameId, const char *key)
{
    const char *txn = DAT_00BF19D0;
    self->Clear();
    self->SetMessageType(0x6773756d);
    self->SetString(DAT_00AE31D8, txn);
    self->SetString(DAT_00AE319C, gameId);
    self->SetString(DAT_00AE3C6C, key);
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
    const char *txn = DAT_00BF1940;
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
    const char *txn = DAT_00BF194C;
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
    const char *txn = DAT_00BF1958;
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
    const char *key = DAT_00BF12AC;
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
    const char *txn = DAT_00BF1964;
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
    const char *txn = DAT_00BF197C;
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
    const char *txn = DAT_00BF1988;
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
    const char *txn = DAT_00BF19A0;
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
    const char *txn = DAT_00BF19B8;
    fields->Clear();
    fields->SetMessageType(0x6773756d);
    fields->SetString("TXN", txn);
    fields->SetString("gameId", gameId);
    sprintf(buffer, "%I64d", userId);
    fields->SetString("userId", buffer);
    fields->SetNumber("includeStats", includeStats ? 1 : 0);
}

unsigned char DAT_00C1D9FA;
void *DAT_00BF12A8 = (void *)"gsum";
void *DAT_00BF1924 = (void *)"";
const char *DAT_00BF1928;
int DAT_00BF192C;
void *DAT_00BF1930 = (void *)"";
const char *DAT_00BF1934;
int DAT_00BF1938;
void *DAT_00BF193C = (void *)"";
int DAT_00BF1944;
void *DAT_00BF1948 = (void *)"";
int DAT_00BF1950;
void *DAT_00BF1954 = (void *)"";
int DAT_00BF195C;
void *DAT_00BF1960 = (void *)"";
int DAT_00BF1968;
void *DAT_00BF196C = (void *)"";
const char *DAT_00BF1970;
int DAT_00BF1974;
void *DAT_00BF1978 = (void *)"";
int DAT_00BF1980;
void *DAT_00BF1984 = (void *)"";
int DAT_00BF198C;
void *DAT_00BF1990 = (void *)"";
const char *DAT_00BF1994;
int DAT_00BF1998;
void *DAT_00BF199C = (void *)"";
int DAT_00BF19A4;
void *DAT_00BF19A8 = (void *)"";
const char *DAT_00BF19AC;
int DAT_00BF19B0;
void *DAT_00BF19B4 = (void *)"";
int DAT_00BF19BC;
void *DAT_00BF19C0 = (void *)"";
const char *DAT_00BF19C4;
int DAT_00BF19C8;
void *DAT_00BF19CC = (void *)"";
const char *DAT_00BF19D0;
int DAT_00BF19D4;
void *DAT_00BF19D8 = (void *)"";
const char *DAT_00BF19DC;
int DAT_00BF19E0;
const char *DAT_00BF19E8;
int DAT_00BF19EC;
const char DAT_00AE3C24[] = "numberOfReporters";
const char DAT_00AE3108[] = "sessionId";
const char DAT_00AE2F38[] = "type";
const char DAT_00AE319C[] = "gameId";
const char DAT_00AE3C6C[] = "key";
