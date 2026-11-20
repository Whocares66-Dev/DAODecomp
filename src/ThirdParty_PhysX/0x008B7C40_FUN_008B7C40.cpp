namespace NXU {
class SchemaStream {
public:
    char pad0[0x9f];
    unsigned char flag;
    void readMem(const void* data, unsigned int size);
    void FUN_008B7AB0(unsigned int* param);
    void FUN_008B7C40(unsigned int* param, unsigned int count);
};
}

// FUNCTION: 0x008B7C40
void NXU::SchemaStream::FUN_008B7C40(unsigned int* param, unsigned int count)
{
    if (flag) {
        for (; count > 0; count = count - 1) {
            FUN_008B7AB0(param);
            param = param + 1;
        }
    } else {
        readMem(param, count * 4);
    }
}
