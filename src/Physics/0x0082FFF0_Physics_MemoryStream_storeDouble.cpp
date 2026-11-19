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
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11(double value);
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
    virtual void storeDword();
    virtual void storeFloat();
    virtual MemoryStream* storeDouble(double value);
    virtual void storeBuffer();
    virtual void Clone();
    virtual ~MemoryStream();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
};
}

// FUNCTION: 0x0082FFF0
Physics::MemoryStream* Physics::MemoryStream::storeDouble(double value)
{
    buffer.p->slot11(value);
    return this;
}
