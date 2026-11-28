// FUNCTION: 0x00880630
int __cdecl IsMouseButton(unsigned int code)
{
    if (code != 0xc && code != 0xd && code != 0xe && code != 0xf && code != 0x10 && code != 0x11 && code != 0x12 &&
        code != 0x13)
        return 0;
    return 1;
}

namespace InputCode
{
// FUNCTION: 0x00880670
int __cdecl IsGamepadButton(unsigned int code)
{
    if (code != 0 && code != 1 && code != 2 && code != 3 && code != 4 && code != 5 && code != 6 && code != 7 &&
        code != 8 && code != 9 && code != 0xa && code != 0xb && code != 0xc && code != 0xd && code != 0xe &&
        code != 0xf && code != 0x10 && code != 0x11 && code != 0x12 && code != 0x13 && code != 0x14 && code != 0x15 &&
        code != 0x16 && code != 0x17 && code != 0x18 && code != 0x19 && code != 0x1a && code != 0x1b && code != 0x1c &&
        code != 0x1d && code != 0x1e && code != 0x1f)
        return 0;
    return 1;
}
} // namespace InputCode
