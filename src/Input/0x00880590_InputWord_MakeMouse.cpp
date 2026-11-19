// Candidate for 0x00880590 InputWord::MakeMouse. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class InputWord {
public:
    unsigned int* MakeMouse(unsigned int* code, unsigned int* mods);
private:
    unsigned int word;
};

// FUNCTION: 0x00880590
unsigned int* InputWord::MakeMouse(unsigned int* code, unsigned int* mods) {
    word = *code | *mods | 0x20000000;
    return (unsigned int*)this;
}
