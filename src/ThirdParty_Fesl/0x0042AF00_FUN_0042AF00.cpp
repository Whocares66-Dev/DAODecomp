extern char* DAT_00BF1580;
typedef struct {
    int unk0[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
    void FUN_004247C0(const char*, int, int);
} FeslRequest;
// Initializes a request with ticket, machine and optional terms version fields.
// FUNCTION: 0x0042AF00
void __stdcall FUN_0042AF00(FeslRequest* p, int a, int b, const char* c, const char* d) {
    char* value = DAT_00BF1580;
    p->FUN_0041FE20();
    p->unk18 = 0x61636374;
    p->FUN_00424690("TXN", value);
    p->FUN_004247C0("ticket", a, b);
    p->FUN_00424690("macAddr", d);
    p->FUN_00424690("consoleId", "012345678");
    if (c) p->FUN_00424690("tosVersion", c);
}


