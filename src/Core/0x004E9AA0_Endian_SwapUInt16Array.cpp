class Endian {
public:
    static void SwapUInt16(void* p);
    static void SwapUInt16Array(void* p, int count);
};

__declspec(noinline) void Endian::SwapUInt16(void* p)
{
    unsigned short* s = (unsigned short*)p;
    *s = (unsigned short)((*s << 8) | (*s >> 8));
}

// FUNCTION: 0x004E9AA0
void Endian::SwapUInt16Array(void* p, int count)
{
    if (count > 0) {
        char* q = (char*)p;
        do {
            SwapUInt16(q);
            q += 2;
            count = count - 1;
        } while (count != 0);
    }
}
