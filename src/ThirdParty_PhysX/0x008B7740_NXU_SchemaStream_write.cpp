namespace NXU {
class SchemaStream {
public:
    void writeMem(const void* data, unsigned int size);
    void write(unsigned int value);
};
}

// FUNCTION: 0x008B7740
void NXU::SchemaStream::write(unsigned int value)
{
    writeMem(&value, 1);
}
