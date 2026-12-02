#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/TagField.h"
#include <string.h>
#include <stdio.h>
#include "Fesl/GameSummaryService.h"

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

static __forceinline bool ReadTxn(Fesl::FeslUnknown_0041F960 *fields, int *buffer)
{
    unsigned char *txn = fields->FUN_0041FC40("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, reinterpret_cast<unsigned char *>(buffer), 32, (unsigned char *)"");
        return true;
    }
    return false;
}

// FUNCTION: 0x004278D0
Fesl::LegacyCommand *__stdcall FUN_004278D0(Fesl::FeslUnknown_0041F960 *fields)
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
void __stdcall FUN_00427980(Fesl::FeslUnknown_0041F960 *self, const char *param2)
{
    const char *value = DAT_00BF1928;
    self->FUN_0041FE20();
    self->SetMessageType(0x6773756d);
    self->FUN_00424690(DAT_00AE31D8, value);
    self->FUN_00424580(DAT_00AE3C24, reinterpret_cast<int>(param2));
}

// FUNCTION: 0x004279C0
void __stdcall FUN_004279C0(Fesl::FeslUnknown_0041F960 *self, char *sessionId, char *type)
{
    const char *txn = DAT_00BF1934;
    self->FUN_0041FE20();
    self->SetMessageType(0x6773756d);
    self->FUN_00424690(DAT_00AE31D8, txn);
    self->FUN_00424690(DAT_00AE3108, sessionId);
    self->FUN_00424580(DAT_00AE2F38, reinterpret_cast<int>(type));
}

// FUNCTION: 0x00427A10
void __stdcall FUN_00427A10(Fesl::FeslUnknown_0041F960 *fields, const char *session, const Fesl::GameSummaryData *data,
                            unsigned count)
{
    int storage[8];
    char *key = reinterpret_cast<char *>(storage);
    const char *txn = DAT_00BF1970;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x6773756d);
    fields->FUN_00424690("TXN", txn);
    if (count > 0)
    {
        fields->FUN_00424690("sessionId", session);
        fields->FUN_00424580("data.[]", count);
        for (unsigned i = 0; i < count; ++i)
        {
            sprintf(key, "data.%d.key", i);
            fields->FUN_00424690(key, data[i].key);
            sprintf(key, "data.%d.size", i);
            fields->FUN_00424580(key, data[i].size);
            sprintf(key, "data.%d.content", i);
            fields->FUN_004249C0(key, data[i].content, data[i].size);
        }
    }
}

// FUNCTION: 0x00427B00
void __stdcall FUN_00427B00(Fesl::FeslUnknown_0041F960 *self, char *param2)
{
    const char *p = DAT_00BF1994;
    self->FUN_0041FE20();
    self->SetMessageType(0x6773756d);
    self->FUN_00424690(DAT_00AE31D8, p);
    self->FUN_00424690(DAT_00AE3108, param2);
}

// FUNCTION: 0x00427B40
void __stdcall FUN_00427B40(Fesl::FeslUnknown_0041F960 *obj, const char *gameId)
{
    const char *value = DAT_00BF19AC;
    obj->FUN_0041FE20();
    obj->SetMessageType(0x6773756d);
    obj->FUN_00424690("TXN", value);
    obj->FUN_00424690("gameId", gameId);
}

// FUNCTION: 0x00427B80
void __stdcall FUN_00427B80(Fesl::FeslUnknown_0041F960 *self, char *gameId, char *teamId)
{
    const char *txn = DAT_00BF19C4;
    self->FUN_0041FE20();
    self->SetMessageType(0x6773756d);
    self->FUN_00424690("TXN", txn);
    self->FUN_00424690("gameId", gameId);
    self->FUN_00424690("teamId", teamId);
}

// FUNCTION: 0x00427BD0
void __stdcall FUN_00427BD0(Fesl::FeslUnknown_0041F960 *self, char *gameId, int chunkSize)
{
    const char *txn = DAT_00BF19DC;
    self->FUN_0041FE20();
    self->SetMessageType(0x6773756d);
    self->FUN_00424690("TXN", txn);
    self->FUN_00424690("gameId", gameId);
    self->FUN_00424580("chunkSize", chunkSize);
}

// FUNCTION: 0x00427C20
void __stdcall FUN_00427C20(Fesl::FeslUnknown_0041F960 *self, char *gameId, char *key)
{
    const char *txn = DAT_00BF19D0;
    self->FUN_0041FE20();
    self->SetMessageType(0x6773756d);
    self->FUN_00424690(DAT_00AE31D8, txn);
    self->FUN_00424690(DAT_00AE319C, gameId);
    self->FUN_00424690(DAT_00AE3C6C, key);
}

// FUNCTION: 0x00427C70
void __stdcall FUN_00427C70(Fesl::FeslUnknown_0041F960 *fields, const char *name, const Fesl::GameSummaryField *first,
                            unsigned firstCount, const Fesl::GameSummaryField *second, unsigned secondCount)
{
    int storage[32];
    char *key = reinterpret_cast<char *>(storage);
    const char *prefix = name;
    unsigned count = secondCount;
    Fesl::FeslUnknown_0041F960 *output = fields;

    sprintf(key, "%s.[]", prefix);
    output->FUN_00424580(key, firstCount + count);
    unsigned i;
    for (i = 0; i < count; ++i)
    {
        sprintf(key, "%s.%d.key", prefix, i);
        output->FUN_00424690(key, second[i].key);
        sprintf(key, "%s.%d.value", prefix, i);
        output->FUN_00424690(key, second[i].value);
    }
    for (i = 0; i < firstCount; ++i, ++count)
    {
        sprintf(key, "%s.%d.key", prefix, count);
        output->FUN_00424690(key, first[i].key);
        sprintf(key, "%s.%d.value", prefix, count);
        output->FUN_00424690(key, first[i].value);
    }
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
