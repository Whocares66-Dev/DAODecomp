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
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void* storeDword(int value);
};

struct BufferHolder {
    MemoryBuffer* p;
    BufferHolder() : p(0) {}
    ~BufferHolder() { delete p; }
};

class MemoryStream : public Graphics::IMemoryFootprint {
public:
    BufferHolder buffer;
    MemoryStream();
    virtual void storeByte();
    virtual void storeWord();
    virtual void* storeDword(int value);
    virtual void storeFloat();
    virtual void storeDouble();
    virtual void storeBuffer();
    virtual void Clone();
    virtual ~MemoryStream();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
};
}

// FUNCTION: 0x0082FFB0
void* Physics::MemoryStream::storeDword(int value)
{
    buffer.p->storeDword(value);
    return this;
}
