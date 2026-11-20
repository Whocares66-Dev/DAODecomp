namespace NXU {
class SchemaStream {
public:
    void write(const void* data);
    void writeMem(const void* data, unsigned int size);
    void FUN_008B78F0(const void* data, unsigned int count);
private:
    char pad0[0x9f];
    unsigned char flag9f;
};
}
// FUNCTION: 0x008B78F0
void NXU::SchemaStream::FUN_008B78F0(const void* data, unsigned int count)
{
    if (flag9f) {
        if (count > 0) {
            do {
                write(data);
                data = (const char*)data + 12;
            } while (--count != 0);
        }
    } else {
        writeMem(data, count * 12);
    }
}
