namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace Physics {
class MemoryBuffer {
public:
    virtual ~MemoryBuffer();
    virtual void readByte();
    virtual void readWord();
    virtual void readDword();
    virtual void readFloat();
    virtual void readDouble();
    virtual void readBuffer();
    virtual void storeByte(unsigned char value);
};

class MemoryStream : public Graphics::IMemoryFootprint {
public:
    MemoryBuffer* buffer;
    MemoryStream* storeByte(unsigned char value);
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
};
}

// FUNCTION: 0x0082FF70
Physics::MemoryStream* Physics::MemoryStream::storeByte(unsigned char value) {
    buffer->storeByte(value);
    return this;
}
