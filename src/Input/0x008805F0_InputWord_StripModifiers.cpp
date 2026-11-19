// Candidate for 0x008805F0 InputWord::StripModifiers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class InputWord {
public:
    unsigned int* StripModifiers(unsigned int* out) const;
private:
    unsigned int word;
};

// FUNCTION: 0x008805F0
unsigned int* InputWord::StripModifiers(unsigned int* out) const {
    *out = word & 0xf00fffff;
    return out;
}
