// Hashes bytes in reverse order using a 33-fold accumulator.
// FUNCTION: 0x0090F0D0
unsigned __stdcall FUN_0090F0D0(const unsigned char* data, unsigned size, unsigned hash)
{
    while (size > 0) {
        hash = data[--size] ^ (hash * 33);
    }
    return hash;
}
