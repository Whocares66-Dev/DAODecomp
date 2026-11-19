// FUNCTION: 0x00880630
int __cdecl IsMouseButton(unsigned int code)
{
    if (code != 0xc && code != 0xd && code != 0xe && code != 0xf && code != 0x10 && code != 0x11 && code != 0x12 && code != 0x13)
        return 0;
    return 1;
}
