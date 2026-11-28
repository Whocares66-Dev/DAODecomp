#pragma once
#include "Physics/MemoryWriteStream.h"

#ifndef WIN32
#define WIN32
#endif
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#include <NxStream.h>
#pragma pop_macro("max")
#pragma pop_macro("min")

namespace Physics
{

struct BufferHolder
{
    MemoryWriteStream *p;
    BufferHolder() : p(0)
    {
    }
    BufferHolder(MemoryWriteStream *value) : p(value)
    {
    }
    ~BufferHolder()
    {
        delete p;
    }
    MemoryWriteStream *operator->()
    {
        return p;
    }
};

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

class MemoryStream : public Graphics::IMemoryFootprint
{
  public:
    MemoryStream();                                 // 0x00830090
    virtual ~MemoryStream();                        // 0x00830100
    virtual void GetMemoryFootprint(int *, int *);  // 0x00830030
    virtual MemoryStream *storeByte(unsigned char); // 0x0082FF70
    virtual MemoryStream *storeWord(NxU16);         // 0x0082FF90
    virtual void *storeDword(int);                  // 0x0082FFB0
    virtual MemoryStream *storeFloat(float);        // 0x0082FFD0
    virtual MemoryStream *storeDouble(double);      // 0x0082FFF0
    virtual MemoryStream *storeBuffer(int, int);    // 0x00830010
    virtual MemoryStream *Clone();                  // 0x00830190
    MemoryReadStream MakeReadStream();              // 0x00830160
    BufferHolder buffer;
};
} // namespace Physics
