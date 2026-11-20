// Counts non-null fields at offsets 0x18, 0x24, 0x30, and 0x3c
// FUNCTION: 0x00A0E1C0
int __fastcall FUN_00A0E1C0(int param_1)
{
    int count = 0;
    int* p = (int*)(param_1 + 0x24);
    for (int i = 0x20; i != 0; --i) {
        if (p[-3] != 0) ++count;
        if (p[0] != 0) ++count;
        if (p[3] != 0) ++count;
        if (p[6] != 0) ++count;
        p += 12;
    }
    return count;
}
