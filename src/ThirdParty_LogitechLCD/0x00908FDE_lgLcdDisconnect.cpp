#pragma optimize("s", on)
struct LcdFunctions
{
    void *unk0[6];
    unsigned long(__stdcall *disconnect)(int);
};
extern int DAT_00C3FAD4;
extern LcdFunctions *DAT_00C4DAE4;

// FUNCTION: 0x00908FDE
unsigned long __stdcall lgLcdDisconnect(int connection)
{
    if (!DAT_00C3FAD4)
        return 0x426;
    LcdFunctions *p = DAT_00C4DAE4;
    return p->disconnect(connection);
}
