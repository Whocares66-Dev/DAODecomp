#include <algorithm>
// FUNCTION: 0x00556220
unsigned short* __stdcall fill_words(unsigned short* dest, unsigned int count, const unsigned short& value) {
    std::fill_n(dest, count, value);
    return dest + count;
}
