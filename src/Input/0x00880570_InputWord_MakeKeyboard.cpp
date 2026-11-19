// Candidate for 0x00880570 InputWord::MakeKeyboard. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class InputWord {
public:
    unsigned int* MakeKeyboard(unsigned int* code, unsigned int* mods);
private:
    unsigned int word;
};

// FUNCTION: 0x00880570
unsigned int* InputWord::MakeKeyboard(unsigned int* code, unsigned int* mods) {
    word = *code | *mods | 0x10000000;
    return &word;
}
