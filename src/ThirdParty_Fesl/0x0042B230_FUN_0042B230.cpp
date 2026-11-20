extern const char* DAT_00BF15E0;
class FeslBuf {
public:
 char pad0[0x18];
 int unk18;
 void Reset();
 void FUN_00424690(const char*, const char*);
};
// Builds an account request from the supplied credentials and product identifier.
// FUNCTION: 0x0042B230
void __stdcall FUN_0042B230(FeslBuf* buf, const char* nuid, const char* password, const char* encrypted, const char* key, const char* product) {
 const char* txn = DAT_00BF15E0;
 buf->Reset();
 buf->unk18 = 0x61636374;
 buf->FUN_00424690("TXN", txn);
 buf->FUN_00424690("key", key);
 if (product && *product) buf->FUN_00424690("productId", product);
 if (encrypted && *encrypted) { buf->FUN_00424690("encryptedInfo", encrypted); return; }
 buf->FUN_00424690("nuid", nuid);
 buf->FUN_00424690("password", password);
}
