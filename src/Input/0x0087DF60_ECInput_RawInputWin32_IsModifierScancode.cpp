namespace ECInput {
class RawInputWin32 {
public:
    static int __stdcall IsModifierScancode(int* scancode);
};
}

// FUNCTION: 0x0087DF60
int __stdcall ECInput::RawInputWin32::IsModifierScancode(int* scancode)
{
    int sc = *scancode;
    if (sc == 0x36 || sc == 0x2a || sc == 0xb8 || sc == 0x38 || sc == 0x9d || sc == 0x1d)
        return 1;
    return 0;
}
