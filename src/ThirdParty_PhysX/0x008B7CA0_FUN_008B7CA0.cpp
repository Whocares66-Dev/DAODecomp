namespace NXU {
class SchemaStream {
public:
    char pad0[0x9f];
    unsigned char mode;
    void read(unsigned int* param);
    void readMem(unsigned int* param, int size);
    void ReadBlock(unsigned int* param, unsigned int count);
};

// FUNCTION: 0x008B7CA0
void NXU::SchemaStream::ReadBlock(unsigned int* param, unsigned int count)
{
    if (mode != 0) {
        for (; count > 0; count = count - 1) {
            read(param);
            param = (unsigned int*)((char*)param + 12);
        }
        return;
    }
    readMem(param, count * 12);
}
}


