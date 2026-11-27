namespace Fesl {
class FeslUnknown_0042C430 {
public:
    virtual void vf00();
    virtual void FUN_00431AA0(unsigned key, int arg);
    void FUN_0042C430(unsigned key, int arg);
};
}

// Virtual thunk forwarding to FeslUnknown_0042C430::FUN_0042C430.
// FUNCTION: 0x00431AA0
void Fesl::FeslUnknown_0042C430::FUN_00431AA0(unsigned key, int arg) {
    FUN_0042C430(key, arg);
}
