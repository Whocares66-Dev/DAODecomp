struct FeslObject {
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual unsigned vf30();
};
struct FeslManager {
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual FeslObject* vf14();
};
extern FeslManager* DAT_00C1DA08;
struct FeslParam { int unk0[5]; unsigned unk14; };
// Compares the current value with the argument's field at offset 0x14.
// FUNCTION: 0x00425490
int __stdcall FUN_00425490(FeslParam* p) {
    FeslObject* obj = DAT_00C1DA08->vf14();
    unsigned limit = p->unk14;
    return obj->vf30() < limit;
}
