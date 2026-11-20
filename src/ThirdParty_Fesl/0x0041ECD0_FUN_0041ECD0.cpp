struct Logger {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void Print(const char*);
    virtual void Log(int, const char*, ...);
};
extern Logger* DAT_00C1D9E8;
struct Entry { char id[32]; char group[32]; unsigned xboxId; };
struct Params { int unk0; Entry* unk4; unsigned unk8; };
// Prints the offline achievement IDs and their associated fields.
// FUNCTION: 0x0041ECD0
void __fastcall FUN_0041ECD0(Params* p) {
    Logger* log = DAT_00C1D9E8;
    log->Print("  AchievementManagerParameters:\n");
    log->Log(0, "\tOfflineAwardIds: (%d total)\n", p->unk8);
    for (unsigned i = 0; i < p->unk8; ++i) {
        Entry* e = &p->unk4[i];
        log->Log(0, "\t  Achievement #%d  - (Group: %s)(Id: %s)(Xbox360Id: %i [0x%x])\n", i, e->group, e->id, e->xboxId, e->xboxId);
    }
}
