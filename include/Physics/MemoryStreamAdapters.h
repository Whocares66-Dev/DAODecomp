#pragma once
#include "Graphics/IMemoryFootprint.h"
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
#include <stddef.h>

namespace Physics
{
// CreateTriangleMesh and CreateConvexMesh (0x00818D60, 0x00818DC0) reserve
// 0x10 bytes for the returned stream. MakeReadStream (0x00830160) fills the
// vptr, data, cursor and length at offsets 0, 4, 8 and 0xC.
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

// Physics::MemoryWriteStream, sizeof 0x18: NxStream (SDK, 13 slots) +
// Graphics::IMemoryFootprint at +4.
// NxStream's 13 slots (SDK order), then Clone. The read* slots are stubs in the
// exe.
class MemoryWriteStream : public NxStream, public Graphics::IMemoryFootprint
{
  public:
    virtual ~MemoryWriteStream();                                  // 0x0083A440
    virtual NxU8 readByte() const;                                 // 0x005C5E80 (returns false)
    virtual NxU16 readWord() const;                                // 0x0064D250
    virtual NxU32 readDword() const;                               // 0x004137B0 (returns 0)
    virtual NxF32 readFloat() const;                               // 0x0083A430 (returns 0)
    virtual NxF64 readDouble() const;                              // 0x0083A430
    virtual void readBuffer(void *buffer, NxU32 size) const;       // 0x00738C90
    virtual NxStream &storeByte(NxU8 b);                           // 0x0083A2C0
    virtual NxStream &storeWord(NxU16 w);                          // 0x0083A2E0
    virtual NxStream &storeDword(NxU32 d);                         // 0x0083A300
    virtual NxStream &storeFloat(NxF32 f);                         // 0x0083A300
    virtual NxStream &storeDouble(NxF64 f);                        // 0x0083A320
    virtual NxStream &storeBuffer(const void *buffer, NxU32 size); // 0x0083A340
    virtual MemoryWriteStream *Clone();                            // slot 13, 0x0083A4C0
    virtual void GetMemoryFootprint(int *size, int *extra);        // 0x0083A530
    // Secondary table at +4: deleting destructor adjustor at 0x0083A420.
    MemoryWriteStream(); // 0x0083A3F0

    NxU8 *buffer;          // +0x8
    NxU32 capacity;        // +0xC
    NxU32 length;          // +0x10
    NxU32 allocationCount; // +0x14
};
} // namespace Physics
