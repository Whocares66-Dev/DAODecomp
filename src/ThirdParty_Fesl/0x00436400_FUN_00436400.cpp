namespace Fesl {
class FeslUnknown_00436020 {
public:
    void FUN_00436020(void* input, bool flag);
    virtual void FUN_00436400(void* input, bool flag);
};
}

// Virtual thunk forwarding to FeslUnknown_00436020::FUN_00436020.
// FUNCTION: 0x00436400
void Fesl::FeslUnknown_00436020::FUN_00436400(void* input, bool flag) {
    FUN_00436020(input, flag);
}
