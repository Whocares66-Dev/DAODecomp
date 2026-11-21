#include <stdio.h>
struct Pair { const char* key; const char* value; };
class FeslBuf { public: void Reset(); char pad[0x18]; unsigned type; };
class FeslObject : public FeslBuf { public: void FUN_00424580(const char*, unsigned); void FUN_00424690(const char*, const char*); void FUN_0042C620(FeslObject*, const char*, struct Data*, unsigned*); void FUN_00427C70(FeslObject*, const char*, unsigned, unsigned, Pair*, unsigned); };
struct Data { __int64 user; __int64 clan; char host, invite, playNow, pad; unsigned position, finish, start, score; char team[64]; char outcome[32]; };
extern const char* DAT_00BF1958;
extern const char* DAT_00BF12AC;
void __stdcall FUN_00427C70(FeslObject*, const char*, unsigned, unsigned, Pair*, unsigned);
// Serializes match details and attributes into a Fesl object.
// FUNCTION: 0x0042C620
void FeslObject::FUN_0042C620(FeslObject* obj, const char* session, Data* data, unsigned* attributes) {
 int storage[8]; int storage2[8]; char* buf = (char*)storage; char* time = (char*)storage2; Pair pair;
 const char* txn = DAT_00BF1958;
 obj->Reset(); obj->type = 0x6773756d;
 obj->FUN_00424690("TXN", txn);
 obj->FUN_00424690("sessionId", session);
 sprintf(buf, "%I64d", data->user);
 obj->FUN_00424690("userId", buf);
 obj->FUN_00424690("teamId", data->team);
 sprintf(buf, "%I64d", data->clan);
 obj->FUN_00424690("clanId", buf);
 obj->FUN_00424580("host", data->host != 0);
 obj->FUN_00424580("playNow", data->playNow != 0);
 obj->FUN_00424580("invite", data->invite != 0);
 obj->FUN_00424580("playerPosition", data->position);
 obj->FUN_00424580("disconnectPoint", 0);
 obj->FUN_00424580("score", data->score);
 obj->FUN_00424580("timePlayed", data->finish - data->start);
 obj->FUN_00424690("outcome", data->outcome);
 const char* key = DAT_00BF12AC;
 sprintf(time, "%u", data->finish);
 pair.key = key; pair.value = time;
 FUN_00427C70(obj, "attributes", attributes[1], attributes[0], &pair, 1);
}


