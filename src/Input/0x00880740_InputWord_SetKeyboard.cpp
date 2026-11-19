// Candidate for 0x00880740 InputWord::SetKeyboard.

class InputWord {
public:
    unsigned int* SetKeyboard(const unsigned int* code);
private:
    unsigned int word;
};

// FUNCTION: 0x00880740
unsigned int* InputWord::SetKeyboard(const unsigned int* code) {
    word = *code | 0x10000000;
    return &word;
}
