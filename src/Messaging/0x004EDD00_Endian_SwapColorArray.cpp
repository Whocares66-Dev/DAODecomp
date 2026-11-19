class Endian {
public:
    static void SwapUInt32Array(void* p, int count);
    static void SwapColorArray(void* p, int count);
    void SwapVector4();
};

// FUNCTION: 0x004EDD00
void Endian::SwapColorArray(void* p, int count)
{
    if ((unsigned)count > 0) {
        Endian* e = (Endian*)p;
        do {
            e->SwapVector4();
            e = (Endian*)((char*)e + 0x10);
            count = count - 1;
        } while (count != 0);
    }
}
