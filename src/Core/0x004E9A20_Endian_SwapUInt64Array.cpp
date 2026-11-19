// Candidate for 0x004E9A20 Endian::SwapUInt64Array.

class Endian {
public:
    static void SwapUInt64(void* p);
    static void SwapUInt64Array(void* p, int count);
};

// FUNCTION: 0x004E9A20
void Endian::SwapUInt64Array(void* p, int count)
{
    if (count > 0) {
        do {
            SwapUInt64(p);
            p = (char*)p + 8;
            count = count - 1;
        } while (count != 0);
    }
}
