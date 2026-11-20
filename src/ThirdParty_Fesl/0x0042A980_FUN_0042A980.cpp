extern char* DAT_00BF1514;
struct FeslTxnObj { char pad0[0x18]; unsigned int tag; void FUN_0041FE20(); void FUN_00424690(const char*, const char*); void FUN_00424580(const char*, int); };
// FUNCTION: 0x0042A980
void __stdcall FUN_0042A980(FeslTxnObj* self, const char* password, const char* newPassword, char encrypted) {
 char* txn = DAT_00BF1514;
 self->FUN_0041FE20();
 self->tag = 0x61636374;
 self->FUN_00424690("TXN", txn);
 self->FUN_00424690("password", password);
 self->FUN_00424690("newPassword", newPassword);
 self->FUN_00424580("returnEncryptedInfo", encrypted != 0);
}
