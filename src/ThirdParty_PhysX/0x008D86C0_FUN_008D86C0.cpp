namespace NXU {
class ImportMemoryWriteBuffer {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual ImportMemoryWriteBuffer* storeWord(unsigned short value);
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void write(const void* data, unsigned int size);
};
}

// Stores a 16-bit word by passing it to the buffer's write slot (2 bytes).
// FUNCTION: 0x008D86C0
NXU::ImportMemoryWriteBuffer* NXU::ImportMemoryWriteBuffer::storeWord(unsigned short value)
{
    write(&value, 2);
    return this;
}
