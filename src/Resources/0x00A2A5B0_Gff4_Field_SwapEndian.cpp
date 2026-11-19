namespace Endian {
void SwapUInt32(void* p);
}

namespace Gff4 {
struct Field {
    void SwapEndian();
};
}

// FUNCTION: 0x00A2A5B0
void Gff4::Field::SwapEndian()
{
    void* p = this;
    int n = 3;
    do {
        Endian::SwapUInt32(p);
        p = (char*)p + 4;
        n = n - 1;
    } while (n != 0);
}
