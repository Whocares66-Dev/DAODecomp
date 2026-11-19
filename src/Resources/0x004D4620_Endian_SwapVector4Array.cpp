class Endian {
public:
    static void SwapUInt32Array(void* p, int count);
    static void SwapVector4Array(void* p, int count);
    void SwapVector4();
};

// FUNCTION: 0x004D4620
void Endian::SwapVector4Array(void* p, int count)
{
    if (count > 0) {
        do {
            ((Endian*)p)->SwapVector4();
            p = (char*)p + 0x10;
            count = count - 1;
        } while (count != 0);
    }
}
