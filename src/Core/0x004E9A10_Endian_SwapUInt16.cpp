class Endian {
public:
    static void SwapUInt16(void* p);
};

// FUNCTION: 0x004E9A10
void Endian::SwapUInt16(void* p)
{
    char* b = (char*)p;
    unsigned short v = b[1] & 0xff;
    v |= (b[0] & 0xff) << 8;
    *(unsigned short*)p = v;
}
