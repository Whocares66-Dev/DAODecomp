// Stores one byte by passing its address and a length of 1 to the buffer's storeBuffer slot.
class NxStream {
public:
    virtual ~NxStream() {}
    virtual void readByte() = 0;
    virtual void readWord() = 0;
    virtual void readDword() = 0;
    virtual void readFloat() = 0;
    virtual void readDouble() = 0;
    virtual void readBuffer() = 0;
    virtual NxStream& storeByte(unsigned char value) = 0;
    virtual void storeWord() = 0;
    virtual void storeDword() = 0;
    virtual void storeFloat() = 0;
    virtual void storeDouble() = 0;
    virtual NxStream& storeBuffer(const void* buffer, unsigned int size) = 0;
};

namespace NXU {
class MemoryWriteBuffer : public NxStream {
public:
    virtual ~MemoryWriteBuffer();
    virtual void readByte();
    virtual void readWord();
    virtual void readDword();
    virtual void readFloat();
    virtual void readDouble();
    virtual void readBuffer();
    virtual NxStream& storeByte(unsigned char value);
    virtual void storeWord();
    virtual void storeDword();
    virtual void storeFloat();
    virtual void storeDouble();
    virtual NxStream& storeBuffer(const void* buffer, unsigned int size);
};
}

// FUNCTION: 0x008D86A0
NxStream& NXU::MemoryWriteBuffer::storeByte(unsigned char value) {
    storeBuffer(&value, 1);
    return *this;
}
