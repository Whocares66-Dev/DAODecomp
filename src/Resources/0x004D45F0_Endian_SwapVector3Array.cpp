// Candidate for 0x004D45F0 Endian::SwapVector3Array.

class Endian {
public:
    static void SwapUInt32Array(void* p, int count);
    static void SwapVector3Array(void* p, int count);
    void SwapVector3();
};

// FUNCTION: 0x004D45F0
void Endian::SwapVector3Array(void* p, int count)
{
    if (0 < count) {
        do {
            ((Endian*)p)->SwapVector3();
            p = (void*)((int)p + 0x10);
            count = count + -1;
        } while (count != 0);
    }
}
