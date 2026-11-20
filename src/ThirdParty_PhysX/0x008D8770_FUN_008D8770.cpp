namespace NXU {
class MemoryWriteBuffer {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual MemoryWriteBuffer* FUN_008D8770(unsigned int value);
    virtual void v11();
    virtual void write(const void* data, unsigned int size);
};
}

// Stores a 32-bit value through the buffer's write slot.
// FUNCTION: 0x008D8770
NXU::MemoryWriteBuffer* NXU::MemoryWriteBuffer::FUN_008D8770(unsigned int value)
{
    write(&value, 4);
    return this;
}
