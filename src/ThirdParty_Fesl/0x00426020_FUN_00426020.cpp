extern char* DAT_00BF161C;
extern const char DAT_00AE31D8[];
extern const char DAT_00AE3810[];
extern const char DAT_00AE3600[];
struct Request {
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, char*);
    void FUN_00424580(const char*, int);
};
struct TransactionOwner {
    void FUN_00425F90(Request*, int, unsigned, const char*);
    void FUN_00426020(Request*, int, unsigned, int);
};
// Forwards transaction metadata into a request and its owner.
// FUNCTION: 0x00426020
void TransactionOwner::FUN_00426020(Request* request, int a, unsigned b, int chunkSize) {
    char* value = DAT_00BF161C;
    request->FUN_0041FE20();
    request->unk18 = 0x61636869;
    request->FUN_00424690(DAT_00AE31D8, value);
    FUN_00425F90(request, a, b, DAT_00AE3810);
    request->FUN_00424580(DAT_00AE3600, chunkSize);
}
