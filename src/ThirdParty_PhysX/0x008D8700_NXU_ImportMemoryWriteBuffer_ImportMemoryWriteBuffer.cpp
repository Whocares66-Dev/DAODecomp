// Candidate for 0x008D8700 NXU::ImportMemoryWriteBuffer::~ImportMemoryWriteBuffer.

namespace ECMemory {
void __cdecl Free(void* p);
}

class NxStream {
public:
    virtual ~NxStream() {}
    virtual void readByte() = 0;
    virtual void readWord() = 0;
    virtual void readDword() = 0;
    virtual void readFloat() = 0;
    virtual void readDouble() = 0;
    virtual void readBuffer() = 0;
    virtual void storeByte(unsigned char value) = 0;
    virtual void storeWord(unsigned short value) = 0;
    virtual void* storeDword(unsigned int value) = 0;
    virtual void* storeDword2(unsigned int value) = 0;
    virtual void storeDouble(double value) = 0;
    virtual void storeBuffer() = 0;
};

namespace NXU {
class ImportMemoryWriteBuffer : public NxStream {
public:
    char pad4[8];
    void* buffer;
    virtual ~ImportMemoryWriteBuffer();
    virtual void readByte();
    virtual void readWord();
    virtual void readDword();
    virtual void readFloat();
    virtual void readDouble();
    virtual void readBuffer();
    virtual void storeByte(unsigned char value);
    virtual void storeWord(unsigned short value);
    virtual void* storeDword(unsigned int value);
    virtual void* storeDword2(unsigned int value);
    virtual void storeDouble(double value);
    virtual void storeBuffer();
};
}

// FUNCTION: 0x008D8700
NXU::ImportMemoryWriteBuffer::~ImportMemoryWriteBuffer() {
    if (buffer) {
        ECMemory::Free(buffer);
        buffer = 0;
    }
}
