struct FeslNode {
    FeslNode* FUN_00439C00(char*);
    FeslNode* FUN_00439AD0(char*);
    bool FUN_00439950(char*, char*, unsigned);
};
struct FeslService {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual FeslNode* v3C();
};
extern FeslService* DAT_00C1D9E4;
struct FeslRequest {
    int unk0;
    char unk4[0x20];
    char unk24[1];
    bool FUN_0043A050(char*, char*, unsigned);
};
// Finds the two nested entries and forwards the request to the result.
// FUNCTION: 0x0043A050
bool FeslRequest::FUN_0043A050(char* a, char* b, unsigned c) {
    FeslNode* p = DAT_00C1D9E4->v3C();
    p = p->FUN_00439C00(unk4);
    if (p) {
        p = p->FUN_00439AD0(unk24);
        if (p) return p->FUN_00439950(a, b, c);
    }
    return false;
}

