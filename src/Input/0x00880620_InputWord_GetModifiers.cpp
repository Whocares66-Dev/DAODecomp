// Candidate for 0x00880620 InputWord::GetModifiers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class InputWord {
public:
    unsigned int GetModifiers() const;
private:
    unsigned int word;
};

// FUNCTION: 0x00880620
unsigned int InputWord::GetModifiers() const {
    return word & 0xff00000;
}
