#pragma optimize("s", on)

struct lgLcdConnectContextW;

struct LcdFunctions
{
    void *unk0[4];
    unsigned long(__stdcall *connectW)(lgLcdConnectContextW *);
};

extern int DAT_00C3FAD4;
extern LcdFunctions *DAT_00C4DAE4;

// Forwards a wide-character LCD connection request when the library is
// initialized.
// FUNCTION: 0x00908FC5
unsigned long __stdcall lgLcdConnectW(lgLcdConnectContextW *context)
{
    if (!DAT_00C3FAD4)
        return 0x426;

    LcdFunctions *table = DAT_00C4DAE4;
    return table->connectW(context);
}
