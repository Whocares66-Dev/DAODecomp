extern int DAT_00C14F1C;
// Finds the third value associated with an unordered pair among three entries.
// FUNCTION: 0x008D91A0
int* __fastcall FUN_008D91A0(int* values, void*, int a, int b)
{
    for (int i = 0; i < 3; ++i) {
        int previous = (i + 1) % 3;
        int next = (i + 2) % 3;
        if (values[i] == a && values[previous] == b)
            return values + next + 3;
        if (values[i] == b && values[previous] == a)
            return values + next + 3;
    }
    return &DAT_00C14F1C;
}
