struct Flag { unsigned char value; Flag(unsigned char x) : value(x) {} Flag(const Flag& x) : value(x.value) {} };
void __stdcall FUN_0094DCF0(int, int, int, int, Flag);
// FUNCTION: 0x0094DEB0
void __stdcall FUN_0094DEB0(int value)
{
    FUN_0094DCF0(0, 0, value, 1, Flag(0x80));
}
