class FeslBuf { public: char pad[0x18]; int unk18; void Reset(); void FUN_00424580(const char*, unsigned); void FUN_00424690(const char*, const char*); };
extern const char* DAT_00BF14A8;
// Builds an account request with credentials and a MAC address.
// FUNCTION: 0x0042A4A0
void __fastcall FUN_0042A4A0(void* self, void*, FeslBuf* buf, const char* nuid, const char* password, char encrypted, const char* info, const char* tos) {
 const char* txn = DAT_00BF14A8;
 buf->Reset();
 buf->unk18 = 0x61636374;
 buf->FUN_00424690("TXN", txn);
 buf->FUN_00424580("returnEncryptedInfo", encrypted != 0);
 if (info && *info) buf->FUN_00424690("encryptedInfo", info);
 else { buf->FUN_00424690("nuid", nuid); buf->FUN_00424690("password", password); }
 void* sub = (char*)self + 4;
 typedef char* (__thiscall *Get)(void*);
 char* data = (*(Get**)sub)[3](sub);
 buf->FUN_00424690("macAddr", data + 0x48);
 if (tos) buf->FUN_00424690("tosVersion", tos);
}
