struct FeslEvent { int unk0; int unk4; char unk8; char unk9; };
struct FeslListener { virtual void unk0(); virtual void Notify(int, FeslEvent*); };
struct FeslObject {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50();
    FeslListener* unk4;
    int pad8[3];
    FeslEvent unk14;
    char pad20[0x49c];
    int unk4BC;
    void FUN_00432A90(bool);
};
// Dispatches an event or invokes the virtual handler based on the argument and state.
// FUNCTION: 0x00432A90
void FeslObject::FUN_00432A90(bool value) {
    if (value) {
    if (unk4BC == 1) {
        FeslEvent event;
        event.unk4 = 0;
        event.unk8 = 0;
        event.unk9 = 0;
        event.unk0 = 5;
        unk4->Notify(11, &event);
    } else {
        unk4->Notify(7, &unk14);
    }
    } else { v50(); }
}
