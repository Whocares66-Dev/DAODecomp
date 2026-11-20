struct FeslRequest {
    void FUN_00424690(const char*, const char*);
};
struct FeslVTable {
    int pad[39];
    void (__thiscall *unk9C)(void*, FeslRequest*, int, int, int, const char*, int, int, int, int);
};
// Forwards the request and adds user and type fields.
// FUNCTION: 0x0042DD20
void __fastcall FUN_0042DD20(FeslVTable** self, void*, FeslRequest* req, const char* user, int a3, int a4, int type, int a6, const char* a7, int a8, int a9, int a10, int a11) {
    (*self)->unk9C(self, req, a3, a4, a6, a7, a8, a9, a10, a11);
    req->FUN_00424690("USER", user);
    req->FUN_00424690("R-USER", user);
    switch (type) {
    case 0: req->FUN_00424690("TYPE", "G"); break;
    case 1: req->FUN_00424690("TYPE", "P"); break;
    }
}
