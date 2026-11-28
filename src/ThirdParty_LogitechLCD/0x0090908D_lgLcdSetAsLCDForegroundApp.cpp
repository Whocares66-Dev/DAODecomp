#pragma optimize("s", on)
extern int DAT_00C3FAD4;
struct LcdFunctions
{
    int pad[23];
    unsigned long(__stdcall *setForeground)(int, int);
};
extern LcdFunctions *DAT_00C4DAE4;

// FUNCTION: 0x0090908D
unsigned long __stdcall lgLcdSetAsLCDForegroundApp(int device, int foreground)
{
    if (!DAT_00C3FAD4)
        return 0x426;
    LcdFunctions *p = DAT_00C4DAE4;
    return p->setForeground(device, foreground);
}
