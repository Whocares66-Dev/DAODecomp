// Writes a 32-bit value: byte by byte, most significant first, when the stream's flag at +0x9f is set; otherwise the raw 4 bytes via writeMem.
namespace NXU {
class SchemaStream {
public:
    char pad0[0x9f];
    unsigned char swapBytes;   // +0x9f: nonzero selects the byte-by-byte path
    void writeMem(const void* data, unsigned int size);
    void write(unsigned int value);
    void write(unsigned char value);
    void FUN_008B7790(unsigned int value);
};
}

// FUNCTION: 0x008B7790
void NXU::SchemaStream::FUN_008B7790(unsigned int value)
{
    if (swapBytes) {
        unsigned char* b = (unsigned char*)&value;
        write(b[3]);
        write(b[2]);
        write(b[1]);
        write(b[0]);
        return;
        return;
    }
    writeMem(&value, 4);
}
