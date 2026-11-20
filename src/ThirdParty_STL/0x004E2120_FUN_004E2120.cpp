#include <string.h>
void __cdecl _invalid_parameter_noinfo();

struct ctype_char {
    char* vfunction11(const char* first, const char* last, int unused, char* dest, unsigned destSize);
};

// FUNCTION: 0x004E2120
char* ctype_char::vfunction11(const char* first, const char* last, int, char* dest, unsigned destSize)
{
    unsigned count = (unsigned)(last - first);
    if (destSize < count)
        _invalid_parameter_noinfo();
    memcpy_s(dest, destSize, first, count);
    return (char*)last;
}
