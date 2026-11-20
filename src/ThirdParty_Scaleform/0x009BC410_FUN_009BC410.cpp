struct ScaleformValue {
    virtual void vf00();
    virtual void vf04();
    virtual int vf08();
    virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28();
    virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38();
    virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual bool vf48();
};
struct ScaleformTarget {
    char unk0;
    void FUN_00983360();
    void FUN_00984200(void*);
};
struct ScaleformArgs { int unk0; ScaleformTarget* unk4; ScaleformValue* unk8; };
// Updates the destination from a qualifying type 27 value, or clears it.
// FUNCTION: 0x009BC410
void FUN_009BC410(ScaleformArgs* args) {
    if (args->unk8 && args->unk8->vf08() == 27 && !args->unk8->vf48()) {
        args->unk4->FUN_00984200(args->unk8 ? (char*)args->unk8 - 16 : 0);
    } else {
        ScaleformTarget* target = args->unk4;
        target->FUN_00983360();
        target->unk0 = 1;
    }
}
