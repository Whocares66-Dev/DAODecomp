extern bool __fastcall FUN_0041D4A0(int year);
// Validates and stores the day for the current month and year.
// FUNCTION: 0x0041D510
int __fastcall FUN_0041D510(char* p, void*, signed char day)
{
    int limit;
    switch (p[4]) {
    case 2:
        limit = FUN_0041D4A0(*(short*)(p + 6)) ? 29 : 28; break;
    case 4: case 6: case 9: case 11:
        limit = 30; break;
    case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        limit = 31; break;
    default:
        return -2;
    }
    if (day > 0 && day <= (signed char)limit) {
        p[5] = day;
        return 0;
    }
    return -3;
}
