struct FeslRequest {
    int pad[8];
    int unk20;
    void FUN_00424690(const char*, const char*);
};
struct FeslVTable {
    int pad[39];
    void (__thiscall *unk9C)(void*, FeslRequest*, int, int, int, int, int, int, int, int);
};
// Forwards the request and sets its status and type.
// FUNCTION: 0x0042DE80
void __fastcall FUN_0042DE80(FeslVTable** self, void*, FeslRequest* req, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11) {
    (*self)->unk9C(self, req, a3, a4, a6, a7, a8, a9, a10, a11);
    req->unk20 = -112;
    switch (a5) {
    case 0: req->FUN_00424690("TYPE", "G"); break;
    case 1: req->FUN_00424690("TYPE", "P"); break;
    }
}

