struct FeslInterface {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual unsigned int unk24();
};

struct FeslObject {
    int unk0;
    FeslInterface* unk4;
    unsigned int FUN_0041E2B0();
};

// Returns the wrapped object's virtual result, or zero when absent.
// FUNCTION: 0x0041E2B0
unsigned int FeslObject::FUN_0041E2B0()
{
    if (unk4 != 0)
        return unk4->unk24();
    return 0;
}
