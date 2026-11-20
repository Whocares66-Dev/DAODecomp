struct FeslHandler {
    virtual void unk0();
    virtual void unk4(int);
    virtual void unk8(unsigned);
    int unk4data;
    int unk8data;
};
struct FeslNode { int unk0; FeslHandler* unk4; };
struct FeslMap {
    int unk0;
    FeslNode** unk4;
    unsigned unk8;
    void FUN_0042A1B0(FeslNode**, unsigned*);
};
struct FeslState {
    int unk0;
    FeslMap unk4;
    char pad10[0x14];
    FeslHandler* unk24;
    int unk28;
    void FUN_0042C430(unsigned, int);
};
// Switches the active handler and invokes its virtual callbacks.
// FUNCTION: 0x0042C430
void FeslState::FUN_0042C430(unsigned key, int arg) {

    if (unk24) {
        unk28 = unk24->unk8data;
        unk24->unk8(key);
        unk24 = 0;
    }
    unsigned saved = key;
    FeslNode* result[2];
    FeslMap* map = &unk4;
    map->FUN_0042A1B0(result, &saved);
    FeslHandler* handler = result[0] == map->unk4[map->unk8] ? 0 : result[0]->unk4;
    unk24 = handler;
    if (handler) handler->unk4(arg);
}

