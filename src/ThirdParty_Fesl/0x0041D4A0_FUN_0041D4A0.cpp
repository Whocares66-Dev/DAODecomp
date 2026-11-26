// Returns true if the given year is a leap year.
// FUNCTION: 0x0041D4A0
bool __fastcall FUN_0041D4A0(int year) {
    if (((year % 4) == 0 && (year % 100) != 0) || ((year % 400) == 0)) {
        return true;
    }
    return false;
}
