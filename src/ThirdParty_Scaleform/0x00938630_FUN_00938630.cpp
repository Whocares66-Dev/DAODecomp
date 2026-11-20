void __fastcall FUN_00983360(unsigned char*);
void __fastcall FUN_00926290(unsigned char**);
// Removes three values from the stack, releasing their contents when needed.
// FUNCTION: 0x00938630
void __fastcall FUN_00938630(unsigned char** s) {
    if (s[0] - 0x30 < s[1]) {
        int n = 3;
        do {
            if (*s[0] >= 5) FUN_00983360(s[0]);
            s[0] -= 0x10;
            if (s[0] < s[1]) FUN_00926290(s);
        } while (--n);
    } else {
        if (*s[0] >= 5) FUN_00983360(s[0]);
        s[0] -= 0x10;
        if (*s[0] >= 5) FUN_00983360(s[0]);
        s[0] -= 0x10;
        if (*s[0] >= 5) FUN_00983360(s[0]);
        s[0] -= 0x10;
    }
}
