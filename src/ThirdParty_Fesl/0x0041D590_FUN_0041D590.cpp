#include <string.h>
// Converts a three-letter month abbreviation to its number.
// FUNCTION: 0x0041D590
int __stdcall FUN_0041D590(const char* text, int* month) {
    if (!_stricmp(text, "JAN")) { *month = 1; return 0; }
    if (!_stricmp(text, "FEB")) { *month = 2; return 0; }
    if (!_stricmp(text, "MAR")) { *month = 3; return 0; }
    if (!_stricmp(text, "APR")) { *month = 4; return 0; }
    if (!_stricmp(text, "MAY")) { *month = 5; return 0; }
    if (!_stricmp(text, "JUN")) { *month = 6; return 0; }
    if (!_stricmp(text, "JUL")) { *month = 7; return 0; }
    if (!_stricmp(text, "AUG")) { *month = 8; return 0; }
    if (!_stricmp(text, "SEP")) { *month = 9; return 0; }
    if (!_stricmp(text, "OCT")) { *month = 10; return 0; }
    if (!_stricmp(text, "NOV")) { *month = 11; return 0; }
    if (!_stricmp(text, "DEC")) { *month = 12; return 0; }
    return -2;
}
