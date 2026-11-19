// Candidate for 0x008805B0 InputWord::MakeAxis.

class InputWord {
public:
    unsigned int* MakeAxis(unsigned int* code);
private:
    unsigned int word;
};

// FUNCTION: 0x008805B0
unsigned int* InputWord::MakeAxis(unsigned int* code) {
    word = *code | 0x30000000;
    return &word;
}
