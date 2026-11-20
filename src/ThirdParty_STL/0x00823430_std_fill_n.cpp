// Body of 0x00823430 that matches the bytes (46 of 46), under a neutral name: not filed as std::fill_n.
// The VC8 header's std::fill_n returns void, so no instantiation of it gives this code.

// Copies *val into count consecutive unsigned ints from dst and returns dst + count.
// FUNCTION: 0x00823430
unsigned int* __stdcall probe_fill_n(unsigned int* dst, unsigned int count, const unsigned int* val)
{
    unsigned int n = count;
    unsigned int* p = dst;
    if (n > 0) {
        do {
            *p = *val;
            --n;
            ++p;
        } while (n > 0);
    }
    return dst + count;
}
