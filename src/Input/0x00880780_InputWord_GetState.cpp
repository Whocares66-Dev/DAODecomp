// Candidate for 0x00880780 InputWord::GetState. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class InputWord {
public:
    unsigned int GetState() const;
private:
    unsigned int word;
};

// FUNCTION: 0x00880780
unsigned int InputWord::GetState() const {
    return word & 0xf0000;
}
