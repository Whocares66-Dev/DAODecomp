// Candidate for 0x0046F0A0 Renderer::SubmissionClass::KeepsCopy. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class SubmissionClass {
public:
    int pad0[0x1b];
    unsigned int unk6C;
    unsigned int rawbits() const { return unk6C; }
    bool KeepsCopy() const;
};
}

// FUNCTION: 0x0046F0A0
bool Renderer::SubmissionClass::KeepsCopy() const {
    bool b = (unsigned char)(unk6C >> 3) & (unsigned char)1;
    return b;
}
