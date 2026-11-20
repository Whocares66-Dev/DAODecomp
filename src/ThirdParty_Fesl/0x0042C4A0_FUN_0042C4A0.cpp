class FeslBuf {
public:
 char pad[0x18]; int unk18;
 void Reset();
 void FUN_00424690(const char*, const char*);
 void FUN_00424580(const char*, int);
};
extern char* DAT_00BF1940;
void __fastcall FUN_00427C70(void*, void*, FeslBuf*, const char*, unsigned, unsigned, int, int);
// Builds a game message and forwards its attributes.
// FUNCTION: 0x0042C4A0
void __fastcall FUN_0042C4A0(void* self, void*, FeslBuf* buf, char* session, char* game, unsigned* attributes) {
 char* txn = DAT_00BF1940;
 buf->Reset();
 buf->unk18 = 0x6773756d;
 buf->FUN_00424690("TXN", txn);
 buf->FUN_00424690("sessionId", session);
 buf->FUN_00424580("ranked", game[0] != 0);
 buf->FUN_00424580("clan", game[1] != 0);
 buf->FUN_00424580("rounds", 1);
 buf->FUN_00424580("secondsPerRound", *(int*)(game + 4));
 buf->FUN_00424580("gameDuration", *(int*)(game + 8));
 buf->FUN_00424690("venueId", game + 12);
 buf->FUN_00424690("gameMode", game + 0x4c);
 unsigned first = *(volatile unsigned*)attributes;
 unsigned second = *(volatile unsigned*)(attributes + 1);
 FUN_00427C70(self, (void*)second, buf, "attributes", second, first, 0, 0);
}


