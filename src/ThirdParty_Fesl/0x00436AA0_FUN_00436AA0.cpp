struct FeslInterface {
    virtual void unk00();
    virtual void unk04(__int64, int);
};
struct FeslObject {
    int unk00;
    FeslInterface* unk04;
    void FUN_00436AA0(unsigned short value);
};
// Forwards a 16-bit value to the interface at offset 4.
// FUNCTION: 0x00436AA0
void FeslObject::FUN_00436AA0(unsigned short value) {
    unk04->unk04(value, 2);
}
