namespace NXU {
class MemoryWriteBuffer {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void storeBuffer(const void*, unsigned);
    MemoryWriteBuffer& storeDouble(double value);
};
}
// Writes a double through the buffer's virtual byte writer.
// FUNCTION: 0x008D8790
NXU::MemoryWriteBuffer& NXU::MemoryWriteBuffer::storeDouble(double value) {
    storeBuffer(&value, 8);
    return *this;
}
