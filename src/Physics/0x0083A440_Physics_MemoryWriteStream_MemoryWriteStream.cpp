class NxAllocator {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5(int value);
};

class NxFoundation {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual NxAllocator* s5();
};

__declspec(dllimport) NxFoundation* NxGetFoundationSDK();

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
    virtual void* storeDword(int value) = 0;
    virtual void storeDouble(double value) = 0;
    virtual void storeBuffer(void* buffer, unsigned int size) = 0;
};

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class MemoryWriteStream : public NxStream, public Graphics::IMemoryFootprint {
public:
    MemoryWriteStream();
    virtual void* Clone();
    virtual ~MemoryWriteStream();
    virtual void readByte();
    virtual void readWord();
    virtual void readDword();
    virtual void readFloat();
    virtual void readDouble();
    virtual void readBuffer();
    virtual void storeByte(unsigned char value);
    virtual void storeWord(unsigned short value);
    virtual void* storeDword(unsigned int value);
    virtual void* storeDword(int value);
    virtual void storeDouble(double value);
    virtual void storeBuffer(void* buffer, unsigned int size);
    virtual void GetMemoryFootprint(int* a, int* b);
    int unk8;
    int unkC;
    int unk10;
    int unk14;
};
}

// FUNCTION: 0x0083A440
Physics::MemoryWriteStream::~MemoryWriteStream()
{
    if (unk8 != 0) {
        NxGetFoundationSDK()->s5()->s5(unk8);
    }
}
