// Candidate for 0x00880760 InputWord::SetMouse. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class InputWord {
public:
    unsigned int* SetMouse(const unsigned int* code);
private:
    unsigned int word;
};

// FUNCTION: 0x00880760
unsigned int* InputWord::SetMouse(const unsigned int* code) {
    word = *code | 0x20000000;
    return &word;
}
