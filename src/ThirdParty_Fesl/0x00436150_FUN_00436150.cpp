namespace Fesl {
class FeslUnknown_00435840 {
public:
    void FUN_00435840(char* text);
    virtual void FUN_00436150(char* text);
};
}

// Virtual thunk forwarding to FeslUnknown_00435840::FUN_00435840.
// FUNCTION: 0x00436150
void Fesl::FeslUnknown_00435840::FUN_00436150(char* text) {
    FUN_00435840(text);
}
