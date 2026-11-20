class ScaleformObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual ScaleformObject* vf40();
    char pad04[0x98];
    ScaleformObject* unk9C;
    char padA0[0x7c];
    ScaleformObject* unk11C;
    char pad120[0x8aa];
    bool unk9CA;
    void FUN_00998740(bool, bool);
    void FUN_0092B0B0(bool, bool);
};
// Updates the associated object and marks the virtual result dirty.
// FUNCTION: 0x0092B0B0
void ScaleformObject::FUN_0092B0B0(bool first, bool second) {
    if (unk9C->unk11C) {
        unk9C->unk11C->FUN_00998740(first, second);
        ScaleformObject* result = vf40();
        if (result) result->unk9CA = true;
    }
}
