// Candidate for 0x004E9A60 Endian::SwapUInt32Array.

class Endian {
public:
    static void SwapUInt32(void* p);
    static void SwapUInt32Array(void* p, int count);
};

// FUNCTION: 0x004E9A60
void Endian::SwapUInt32Array(void* p, int count)
{
    if (count > 0) {
        char* q = (char*)p;
        do {
            SwapUInt32(q);
            q += 4;
            count = count - 1;
        } while (count != 0);
    }
}
