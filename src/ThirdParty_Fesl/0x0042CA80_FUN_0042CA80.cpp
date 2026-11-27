#include <stdio.h>

struct FeslBuf {
    void Reset();
};

struct FeslObject {
    char pad[0x18];
    unsigned unk18;
    void FUN_00424580(const char*, unsigned);
    void FUN_00424690(const char*, const char*);
};

struct FeslKeyValue {
    const char* key;
    const char* value;
};

struct FeslPlayer {
    __int64 userId;
    __int64 clubId;
};

struct FeslTeam {
    const char* teamId;
    int unk4;
    __int64 clubId;
};

extern const char* DAT_00BF19A0;

struct FeslService {
    void FUN_00427C70(FeslObject*, const char*, FeslKeyValue*, unsigned, FeslKeyValue*, unsigned);
    void FUN_0042CA80(FeslObject* obj, unsigned maxGames, int ranked, int clan,
                      const char* venue, const char* mode,
                      FeslPlayer* players, unsigned np,
                      FeslTeam* teams, unsigned nt,
                      FeslKeyValue* attrs, unsigned na);
};

// Serializes player, team and attribute data into a Fesl object.
// FUNCTION: 0x0042CA80
void FeslService::FUN_0042CA80(FeslObject* obj, unsigned maxGames, int ranked, int clan,
                               const char* venue, const char* mode,
                               FeslPlayer* players, unsigned np,
                               FeslTeam* teams, unsigned nt,
                               FeslKeyValue* attrs, unsigned na)
{
    const char* txn = DAT_00BF19A0;
    ((FeslBuf*)obj)->Reset();
    obj->unk18 = 0x6773756d;
    obj->FUN_00424690("TXN", txn);
    obj->FUN_00424580("maxGames", maxGames);
    const char* values[3] = { "no", "yes", "any" };
    obj->FUN_00424690("ranked", values[ranked]);
    obj->FUN_00424690("clan", values[clan]);
    obj->FUN_00424690("venueId", venue);
    obj->FUN_00424690("gameMode", mode);
    obj->FUN_00424580("players.[]", np);
    int valueStorage[8];
    int keyStorage[16];
    char* value = (char*)valueStorage;
    char* key = (char*)keyStorage;
    for (unsigned i = 0; i < np; ++i, ++players) {
        sprintf(key, "players.%d.userId", i);
        sprintf(value, "%I64d", players->userId);
        obj->FUN_00424690(key, value);
        sprintf(key, "players.%d.clubId", i);
        sprintf(value, "%I64d", players->clubId);
        obj->FUN_00424690(key, value);
    }
    obj->FUN_00424580("teams.[]", nt);
    for (unsigned j = 0; j < nt; ++j, ++teams) {
        sprintf(key, "teams.%d.teamId", j);
        obj->FUN_00424690(key, teams->teamId);
        sprintf(key, "teams.%d.clubId", j);
        sprintf(value, "%I64d", teams->clubId);
        obj->FUN_00424690(key, value);
    }
    obj->FUN_00424580("chunkSize", 20);
    FUN_00427C70(obj, "attributes", attrs, na, 0, 0);
}
