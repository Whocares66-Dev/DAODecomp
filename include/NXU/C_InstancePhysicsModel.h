#pragma once
// NXU (the game's Collada exporter) node C_InstancePhysicsModel. Size 0x4C: the
// allocation before its constructor 0x8CF890 pushes 76. Base C_Base (RTTI);
// vftable 0xB38F30, 3 slots. Member offsets and types are the constructor's
// stores only: an attribute-name lookup result (call 0x008CBD80) is a const
// char*, an atoi result an int, fst/fstp a float, a byte store an unsigned
// char; dwords it only zeroes stay unsigned.
#include "NXU/C_Base.h"
#include <stddef.h>

namespace NXU {
class C_InstancePhysicsModel : public C_Base {
public:
  virtual ~C_InstancePhysicsModel();
  virtual int GetKind();          // slot 1
  virtual void setText(int, int); // slot 2
  const char *m18;                // +0x18 ctor 0x8CF890
  unsigned m1C;                   // +0x1C ctor 0x8CF890
  unsigned m20;                   // +0x20 ctor 0x8CF890
  unsigned m24;                   // +0x24 ctor 0x8CF890
  char pad_0028[0x4];             // +0x28 not stored by the constructor
  unsigned m2C;                   // +0x2C ctor 0x8CF890
  unsigned m30;                   // +0x30 ctor 0x8CF890
  unsigned m34;                   // +0x34 ctor 0x8CF890
  char pad_0038[0x4];             // +0x38 not stored by the constructor
  unsigned m3C;                   // +0x3C ctor 0x8CF890
  unsigned m40;                   // +0x40 ctor 0x8CF890
  unsigned m44;                   // +0x44 ctor 0x8CF890
  char pad_0048[0x4];             // +0x48 to the proven end
};
typedef char C_InstancePhysicsModel_size[sizeof(C_InstancePhysicsModel) == 0x4C
                                             ? 1
                                             : -1];
} // namespace NXU
