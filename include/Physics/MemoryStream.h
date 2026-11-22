#pragma once
class NxStream {
public:
    virtual ~NxStream();
    virtual void readByte() = 0;
    virtual void readWord() = 0;
    virtual void readDword() = 0;
    virtual void readFloat() = 0;
    virtual void readDouble() = 0;
    virtual void readBuffer() = 0;
    virtual void storeByte() = 0;
    virtual void storeWord() = 0;
    virtual void* storeDword(unsigned int value) = 0;
    virtual void* storeDword(int value) = 0;
    virtual void storeDouble() = 0;
    virtual void storeBuffer() = 0;
};


#ifndef DAO_IMEMORYFOOTPRINT_DECLARED
#define DAO_IMEMORYFOOTPRINT_DECLARED
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*) = 0;
};
}
#endif

namespace Physics {
class Inner : public Graphics::IMemoryFootprint {
public:
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*) {}
};
class MemoryBuffer {
public:
    virtual ~MemoryBuffer();
    virtual void readByte();
    virtual void readWord();
    virtual void readDword();
    virtual void readFloat();
    virtual void readDouble();
    virtual void readBuffer();
    virtual void storeByte(unsigned char);
    virtual void slot8(int);
    virtual void* storeDword(int);
    virtual void storeFloatValue(float);
    virtual void slot11(double);
    virtual void* storeBuffer(int, int);
    virtual MemoryBuffer* Clone();
    Inner imf;
};
struct BufferHolder {
    MemoryBuffer* p;
    BufferHolder() : p(0) {}
    BufferHolder(MemoryBuffer* value) : p(value) {}
    ~BufferHolder() { delete p; }
    MemoryBuffer* operator->() { return p; }
};
struct MemoryStreamData { int pad0[2]; int unk8; int pad1; int unk10; };
class MemoryReadStream : public NxStream {
public:
    MemoryReadStream(int a, int b) : unk4(a), unk8(a), unkC(b) {}
    virtual ~MemoryReadStream() {}
    virtual void readByte(); virtual void readWord(); virtual void readDword(); virtual void readFloat(); virtual void readDouble(); virtual void readBuffer(); virtual void storeByte(); virtual void storeWord(); virtual void* storeDword(unsigned int); virtual void* storeDword(int); virtual void storeDouble(); virtual void storeBuffer();
    int unk4, unk8, unkC;
};
class MemoryStream : public Graphics::IMemoryFootprint {
public:
    MemoryStream();
    virtual ~MemoryStream();
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
    virtual MemoryStream* storeByte(unsigned char);
    virtual MemoryStream* storeWord(int);
    virtual void* storeDword(int);
    virtual MemoryStream* storeFloat(float);
    virtual MemoryStream* storeDouble(double);
    virtual MemoryStream* storeBuffer(int, int);
    virtual MemoryStream* Clone();
    MemoryReadStream MakeReadStream();
    BufferHolder buffer;
};
}

