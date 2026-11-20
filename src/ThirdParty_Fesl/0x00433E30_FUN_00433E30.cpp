struct FeslTarget {
    void FUN_00433B10(int a, int b, int c, int d);
};

struct FeslWrapper {
    int unk0;
    FeslTarget* target;
    void FUN_00433E30(int a, int b, int c, int d);
};

// FUNCTION: 0x00433E30
void FeslWrapper::FUN_00433E30(int a, int b, int c, int d)
{
    if (target)
        target->FUN_00433B10(a, b, c, d);
}
