typedef struct {
    char unk0[0x18];
    int unk18;
    char unk1C[0xc];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char*, int);
} Record;
typedef struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c();
    virtual void f50(); virtual void f54();
    virtual void f58(Record*, const char*, const char*);
} Interface;
// Initializes a record and sends it to the supplied interface.
// FUNCTION: 0x00429020
void __stdcall FUN_00429020(Record* record, int lid, int gid, Interface* target)
{
    record->FUN_0041FE20();
    record->unk18 = 0x55474445;
    record->unk28 = 3;
    record->FUN_00424580("LID", lid);
    record->FUN_00424580("GID", gid);
    target->f58(record, "D-", "");
}
