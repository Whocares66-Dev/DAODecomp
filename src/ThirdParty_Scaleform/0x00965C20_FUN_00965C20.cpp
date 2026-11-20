struct ScaleformValue {
    virtual void vf00();
    virtual void vf04();
    virtual int vf08();
};
struct ScaleformTarget {
    char unk0;
    void FUN_00983360();
    void FUN_00984200(void*);
};
struct ScaleformArgs {
    int unk0;
    ScaleformTarget* unk4;
    ScaleformValue* unk8;
};
// Updates the destination from a type 11 value, or clears it.
// FUNCTION: 0x00965C20
void FUN_00965C20(ScaleformArgs* args) {
    if (args->unk8 && args->unk8->vf08() == 11) {
        args->unk4->FUN_00984200(args->unk8 ? (char*)args->unk8 - 16 : 0);
    } else {
        ScaleformTarget* target = args->unk4;
        target->FUN_00983360();
        target->unk0 = 0;
    }
}
