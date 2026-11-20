class FeslBuf {
public:
 char pad[0x18]; int unk18;
 void Reset();
 void FUN_00424690(const char*, const char*);
 void FUN_00424580(const char*, int);
};
extern char* DAT_00BF194C;
void __fastcall FUN_00427C70(void*, void*, FeslBuf*, const char*, unsigned, unsigned, int, int);
struct Team { char id[0x40]; int unk40, unk44, unk48; };
// Builds a team message and forwards its attributes.
// FUNCTION: 0x0042C580
void __fastcall FUN_0042C580(void* self, void*, FeslBuf* buf, char* session, Team* team, unsigned* attributes) {
 char* txn = DAT_00BF194C;
 buf->Reset();
 buf->unk18 = 0x6773756d;
 buf->FUN_00424690("TXN", txn);
 buf->FUN_00424690("sessionId", session);
 buf->FUN_00424690("teamId", (char*)team);
 buf->FUN_00424580("numPlayers", team->unk40);
 buf->FUN_00424580("score", team->unk44);
 buf->FUN_00424580("teamPosition", team->unk48);
 FUN_00427C70(self, (void*)attributes[1], buf, "attributes", attributes[1], attributes[0], 0, 0);
}

