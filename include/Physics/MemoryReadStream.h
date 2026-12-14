#pragma once

#ifndef WIN32
#define WIN32
#endif
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <Nx.h>
#include <NxStream.h>
#pragma pop_macro("max")
#pragma pop_macro("min")

namespace Physics
{

class MemoryReadStream : public NxStream
{
  public:
    MemoryReadStream(const NxU8 *buffer, NxU32 size) : data(buffer), cursor(buffer), length(size)
    {
    }
    virtual ~MemoryReadStream()
    {
    }

    virtual unsigned char readByte() const;                       // 0x0083A580
    virtual unsigned short readWord() const;                      // 0x0083A590
    virtual unsigned int readDword() const;                       // 0x0083A5A0
    virtual float readFloat() const;                              // 0x0083A5B0
    virtual double readDouble() const;                            // 0x0083A5D0
    virtual void readBuffer(void *destination, NxU32 size) const; // 0x0083A5F0

    virtual NxStream &storeByte(NxU8)
    {
        return *this;
    }
    virtual NxStream &storeWord(NxU16)
    {
        return *this;
    }
    virtual NxStream &storeDword(NxU32)
    {
        return *this;
    }
    virtual NxStream &storeFloat(NxF32)
    {
        return *this;
    }
    virtual NxStream &storeDouble(NxF64)
    {
        return *this;
    }
    virtual NxStream &storeBuffer(const void *, NxU32)
    {
        return *this;
    }

    const NxU8 *data;           // +0x4
    mutable const NxU8 *cursor; // +0x8
    NxU32 length;               // +0xC
};

} // namespace Physics
