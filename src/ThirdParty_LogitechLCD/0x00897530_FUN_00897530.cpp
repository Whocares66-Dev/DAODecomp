class CLCDOutput {
public:
    int FUN_008988A0(int mode, int index);
    char pad0[0xD0];
};

class CEzLcd {
public:
    char pad0[0x214];
    CLCDOutput lcdOutput;
    char pad2E4[0x50];
    int unk334;
    int unk338;

    int FUN_008974F0(int mode);
    int FUN_00897530(int mode);
};
// Tries the requested LCD mode, then tries the fallback modes in priority order.
// FUNCTION: 0x00897530
int CEzLcd::FUN_00897530(int mode)
{
    unk338 = mode;
    if (lcdOutput.FUN_008988A0(mode, 0)) {
        if (unk334 != mode && !FUN_008974F0(mode)) {
            unk334 = mode;
            return 0;
        }
    } else {
        if (lcdOutput.FUN_008988A0(8, 0)) {
            if (unk334 != 8 && !FUN_008974F0(8)) unk334 = 8;
        }
        else if (lcdOutput.FUN_008988A0(4, 0)) {
            if (unk334 != 4 && !FUN_008974F0(4)) unk334 = 4;
        }
        else if (lcdOutput.FUN_008988A0(1, 0)) {
            if (unk334 != 1 && !FUN_008974F0(1)) unk334 = 1;
        }
        else if (lcdOutput.FUN_008988A0(2, 0)) {
            if (unk334 != 2 && !FUN_008974F0(2)) unk334 = 2;
        }
        else if (lcdOutput.FUN_008988A0(0x80000000, 0)) {
            if (unk334 != 0x80000000 && !FUN_008974F0(0x80000000)) unk334 = 0x80000000;
        }
    }
    return 0x80004005;
}
