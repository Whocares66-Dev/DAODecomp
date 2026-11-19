// 0x00830220 is the compiler-generated scalar deleting destructor of Physics::MemoryStream.
// The real body (0x00830100) matches below; the deleting destructor is emitted from the vftable
// and compared by daocheck as an aux section (no problem reported), but it has no source line so
// a FUNCTION tag cannot bind to it.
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
    virtual void storeDouble();
    virtual void storeBuffer();
    virtual void Clone();
    virtual ~MemoryStream();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
};
}

// FUNCTION: 0x00830100
Physics::MemoryStream::~MemoryStream() {
}

Physics::MemoryStream::MemoryStream() {}
