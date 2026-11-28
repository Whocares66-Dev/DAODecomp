#pragma once
// NXU (the game's Collada exporter) node C_RigidBody. Size 0xA4: the allocation
// before its constructor 0x8CF2E0 pushes 164. Base C_Base (RTTI); vftable
// 0xB38EF8, 3 slots. Member offsets and types are the constructor's stores
// only: an attribute-name lookup result (call 0x008CBD80) is a const char*, an
// atoi result an int, fst/fstp a float, a byte store an unsigned char; dwords
// it only zeroes stay unsigned.
#include "NXU/C_Base.h"
#include <stddef.h>

namespace NXU
{
class C_RigidBody : public C_Base
{
  public:
    virtual ~C_RigidBody();
    virtual int GetKind();          // slot 1
    virtual void setText(int, int); // slot 2
    unsigned m18;                   // +0x18 ctor 0x8CF2E0
    unsigned char m1C;              // +0x1C ctor 0x8CF2E0
    char pad_001D[0x3];             // +0x1D not stored by the constructor
    float m20;                      // +0x20 ctor 0x8CF2E0
    float m24;                      // +0x24 ctor 0x8CF2E0
    float m28;                      // +0x28 ctor 0x8CF2E0
    float m2C;                      // +0x2C ctor 0x8CF2E0
    float m30;                      // +0x30 ctor 0x8CF2E0
    float m34;                      // +0x34 ctor 0x8CF2E0
    float m38;                      // +0x38 ctor 0x8CF2E0
    float m3C;                      // +0x3C ctor 0x8CF2E0
    float m40;                      // +0x40 ctor 0x8CF2E0
    float m44;                      // +0x44 ctor 0x8CF2E0
    float m48;                      // +0x48 ctor 0x8CF2E0
    float m4C;                      // +0x4C ctor 0x8CF2E0
    float m50;                      // +0x50 ctor 0x8CF2E0
    float m54;                      // +0x54 ctor 0x8CF2E0
    float m58;                      // +0x58 ctor 0x8CF2E0
    float m5C;                      // +0x5C ctor 0x8CF2E0
    unsigned m60;                   // +0x60 ctor 0x8CF2E0
    unsigned m64;                   // +0x64 ctor 0x8CF2E0
    unsigned m68;                   // +0x68 ctor 0x8CF2E0
    unsigned m6C;                   // +0x6C ctor 0x8CF2E0
    char pad_0070[0x4];             // +0x70 not stored by the constructor
    unsigned char m74;              // +0x74 ctor 0x8CF2E0
    unsigned char m75;              // +0x75 ctor 0x8CF2E0
    char pad_0076[0x2];             // +0x76 not stored by the constructor
    float m78;                      // +0x78 ctor 0x8CF2E0
    float m7C;                      // +0x7C ctor 0x8CF2E0
    float m80;                      // +0x80 ctor 0x8CF2E0
    float m84;                      // +0x84 ctor 0x8CF2E0
    float m88;                      // +0x88 ctor 0x8CF2E0
    float m8C;                      // +0x8C ctor 0x8CF2E0
    unsigned m90;                   // +0x90 ctor 0x8CF2E0
    unsigned char m94;              // +0x94 ctor 0x8CF2E0
    unsigned char m95;              // +0x95 ctor 0x8CF2E0
    unsigned char m96;              // +0x96 ctor 0x8CF2E0
    unsigned char m97;              // +0x97 ctor 0x8CF2E0
    unsigned char m98;              // +0x98 ctor 0x8CF2E0
    char pad_0099[0x3];             // +0x99 not stored by the constructor
    unsigned m9C;                   // +0x9C ctor 0x8CF2E0
    float mA0;                      // +0xA0 ctor 0x8CF2E0
};
typedef char C_RigidBody_size[sizeof(C_RigidBody) == 0xA4 ? 1 : -1];
} // namespace NXU
