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
    virtual void slot8(int value);
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual MemoryBuffer* Clone();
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
    virtual MemoryStream* storeWord(int value);
    virtual void storeDword();
    virtual void storeFloat();
    virtual void storeDouble();
    virtual void storeBuffer();
    virtual MemoryStream* Clone();
    virtual ~MemoryStream();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
};
}

// FUNCTION: 0x00830190
Physics::MemoryStream* Physics::MemoryStream::Clone() {
    MemoryStream* result = new MemoryStream();
    if (result->buffer.p) {
        delete result->buffer.p;
        result->buffer.p = 0;
    }
    MemoryBuffer* src = buffer.p;
    result->buffer.p = src->Clone();
    return result;
}
