class GASCFunctionObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual bool vf28();
    int FUN_00980B70(GASCFunctionObject* other);
    int pad04[11];
    int unk30;
};
// Tests the other object and compares the fields at offset 0x30.
// FUNCTION: 0x00980B70
int GASCFunctionObject::FUN_00980B70(GASCFunctionObject* other) {
    if (other->vf28() && unk30 == other->unk30) return 1;
    return 0;
}

