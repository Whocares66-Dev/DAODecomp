namespace ECInput {
class RawInputWin32 {
public:
    void GetInputState(unsigned int* word, void* out);
    void QueryAxisState(unsigned int* word, void* out);
    void QueryMouseState(unsigned int* word, void* out);
    void IsKeyDownWithModifiers(unsigned int* word, void* out);
    char pad0[0x2a];
};
}

// FUNCTION: 0x0087E350
void ECInput::RawInputWin32::GetInputState(unsigned int* word, void* out)
{
    switch (*word & 0xf0000000) {
    case 0x10000000:
        IsKeyDownWithModifiers(word, out);
        return;
    case 0x20000000:
        QueryMouseState(word, out);
        return;
    case 0x30000000:
        QueryAxisState(word, out);
        return;
    }
}
