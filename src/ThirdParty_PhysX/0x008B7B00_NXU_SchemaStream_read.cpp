namespace NXU {
class SchemaStream {
public:
    char pad0[0x9f];
    unsigned char swapBytes;
    void read(unsigned int* param);
    void readMem(unsigned int* data, unsigned int size);
    void FUN_008B7AB0(unsigned int* param);
};
}

// FUNCTION: 0x008B7B00
void NXU::SchemaStream::read(unsigned int* param)
{
    if (swapBytes) {
        FUN_008B7AB0(param);
        FUN_008B7AB0((unsigned int*)((char*)param + 4));
        FUN_008B7AB0((unsigned int*)((char*)param + 8));
    } else {
        readMem(param, 0xc);
    }
}

