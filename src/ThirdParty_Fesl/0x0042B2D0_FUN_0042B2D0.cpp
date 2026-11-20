struct FeslObject {
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};
extern char* DAT_00BF15EC;

// Stores the transaction type and adds key/value fields to a request.
// FUNCTION: 0x0042B2D0
void __stdcall FUN_0042B2D0(FeslObject* request, const char* key, const char* productId) {
    char* txn = DAT_00BF15EC;
    request->FUN_0041FE20();
    request->unk18 = 0x61636374;
    request->FUN_00424690("TXN", txn);
    request->FUN_00424690("key", key);
    if (productId && *productId) {
        request->FUN_00424690("productId", productId);
    }
}

