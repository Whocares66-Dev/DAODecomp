#pragma once
// Drafted by tools/gen_headers.py for Physics::MemoryWriteStream: verify and fix; every line is from what matched files prove.
// sizeof 0x18 (structs.csv / matched files), 1 virtual slots own, 13 overrides.
#include "Graphics/IMemoryFootprint.h"
#include "Physics/MemoryStream.h"
#include <stddef.h>
namespace Physics { class MemoryStream; }

namespace Physics {
class MemoryWriteStream : public NxStream, public Graphics::IMemoryFootprint {
public:
    virtual void* Clone();  // new slot 13, 0x0083A4C0
    virtual ~MemoryWriteStream();  // override slot 0, 0x0083A560
    virtual void readByte();  // override slot 1, 0x005C5E80
    virtual unsigned short GetLoadKind();  // override slot 2, 0x0064D250
    virtual void readDword();  // override slot 3, 0x004137B0
    virtual void readFloat();  // override slot 4, 0x0083A430
    virtual void readDouble();  // override slot 5, 0x0083A430
    virtual void readBuffer(void*dst, unsigned int size);  // override slot 6, 0x00738C90
    virtual void storeByte(unsigned char);  // override slot 7, 0x0083A2C0
    virtual MemoryStream* storeWord(int);  // override slot 8, 0x0083A2E0
    virtual void* storeDword(unsigned int value);  // override slot 9, 0x0083A300
    virtual void* storeDword_slot10(unsigned int value);  // override slot 10, 0x0083A300
    virtual MemoryStream* storeDouble(double);  // override slot 11, 0x0083A320
    virtual void* storeBuffer(int, int);  // override slot 12, 0x0083A340
    // virtual ~MemoryWriteStream();  // override slot 0 of the table at +4, 0x0083A420 (not declared: secondary table)
    // virtual void GetMemoryFootprint(int*, int*);  // override slot 1 of the table at +4, 0x0083A530 (not declared: secondary table)
    MemoryWriteStream();  // 0x0083A3F0

    int unk8;  // +0x8
    int unkC;  // +0xC
    int unk10;  // +0x10
    int unk14;  // +0x14
};
}
typedef char Physics__MemoryWriteStream_off_unk8[offsetof(Physics::MemoryWriteStream, unk8) == 0x8 ? 1 : -1];
typedef char Physics__MemoryWriteStream_off_unkC[offsetof(Physics::MemoryWriteStream, unkC) == 0xC ? 1 : -1];
typedef char Physics__MemoryWriteStream_off_unk10[offsetof(Physics::MemoryWriteStream, unk10) == 0x10 ? 1 : -1];
typedef char Physics__MemoryWriteStream_off_unk14[offsetof(Physics::MemoryWriteStream, unk14) == 0x14 ? 1 : -1];
typedef char Physics__MemoryWriteStream_size[sizeof(Physics::MemoryWriteStream) == 0x18 ? 1 : -1];
