class Endian {
public:
    static void SwapUInt64(void* p);
};

// FUNCTION: 0x004E9930
void Endian::SwapUInt64(void* p)
{
    unsigned __int64& v = *(unsigned __int64*)p;
    unsigned __int64 l = ((((((v << 16) | (v & 0xff00ULL)) << 16) | (v & 0xff0000ULL)) << 16) | (v & 0xff000000ULL)) << 8;
    unsigned __int64 r = (unsigned __int64)((unsigned char*)p)[7] | ((v >> 40) & 0xff00ULL) | ((v >> 24) & 0xff0000ULL) | ((v >> 8) & 0xff000000ULL);
    v = l | r;
}
