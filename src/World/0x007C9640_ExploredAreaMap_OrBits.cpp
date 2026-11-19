class ExploredAreaMap {
public:
    char pad0[0x10];
    unsigned char* bits;
    int bitsSize;
    void OrBits(void* data, unsigned int size);
};

// FUNCTION: 0x007C9640
void ExploredAreaMap::OrBits(void* data, unsigned int size)
{
    if (size == bitsSize) {
        int i = 0;
        if ((int)size > 0) {
            do {
                bits[i] = bits[i] | *(unsigned char*)((int)data + i);
                i = i + 1;
            } while (i < (int)size);
        }
    }
}
