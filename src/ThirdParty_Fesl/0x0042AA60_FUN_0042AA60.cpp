struct FUN_0042AA60_Object {
    int pad0[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};

extern char* DAT_00BF152C;

// FUNCTION: 0x0042AA60
void __stdcall FUN_0042AA60(FUN_0042AA60_Object* object, char* nuid, char* password) {
    char* txn = DAT_00BF152C;
    object->FUN_0041FE20();
    object->unk18 = 0x61636374;
    object->FUN_00424690("TXN", txn);
    object->FUN_00424690("nuid", nuid);
    object->FUN_00424690("password", password);
}
