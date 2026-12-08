#pragma once
// Physics::MemoryWriteStream, sizeof 0x18: NxStream (SDK, 13 slots) +
// Graphics::IMemoryFootprint at +4.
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
    virtual MemoryWriteStream *Clone();                                         // slot 13, 0x0083A4C0
    virtual void GetMemoryFootprint(int *size, int *extra);        // 0x0083A530
    // Secondary table at +4: deleting destructor adjustor at 0x0083A420.
    MemoryWriteStream(); // 0x0083A3F0

    NxU8 *buffer;          // +0x8
    NxU32 capacity;        // +0xC
    NxU32 length;          // +0x10
    NxU32 allocationCount; // +0x14
};
} // namespace Physics
typedef char Physics__MemoryWriteStream_off_buffer[offsetof(Physics::MemoryWriteStream, buffer) == 0x8 ? 1 : -1];
typedef char
    Physics__MemoryWriteStream_off_allocationCount[offsetof(Physics::MemoryWriteStream, allocationCount) == 0x14 ? 1
                                                                                                                 : -1];
typedef char Physics__MemoryWriteStream_size[sizeof(Physics::MemoryWriteStream) == 0x18 ? 1 : -1];
