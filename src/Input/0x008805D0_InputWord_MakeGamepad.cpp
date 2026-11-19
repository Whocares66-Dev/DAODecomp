class InputWord {
public:
    unsigned int* MakeGamepad(unsigned int* code);
private:
    unsigned int word;
};

// FUNCTION: 0x008805D0
unsigned int* InputWord::MakeGamepad(unsigned int* code) {
    word = *code | 0x40000000;
    return &word;
}
