#pragma optimize("s", on)

extern int DAT_00C3FAD4;

struct LcdFunctions {
    int pad[11];
    unsigned long (__stdcall *close)(int device);
};

extern LcdFunctions* DAT_00C4DAE4;

// FUNCTION: 0x00909042
unsigned long __stdcall lgLcdClose(int device)
{
    if (!DAT_00C3FAD4)
        return 0x426;

    LcdFunctions* functions = DAT_00C4DAE4;
    return functions->close(device);
}
