namespace ECInput {
class RawInputWin32 {
public:
    bool IsScancodeDown(int* scancode);
    int pad0[0xf];
    char pad1;
    unsigned char keyboardState[256];
};
}

// FUNCTION: 0x0087DE50
bool ECInput::RawInputWin32::IsScancodeDown(int* scancode)
{
    unsigned int v = (signed char)keyboardState[*scancode];
    return (v >> 7) & 1;
}
