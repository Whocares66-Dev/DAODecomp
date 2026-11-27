#pragma once
// NXU (the game's Collada exporter) node C_LibraryPhysicsScenes. Size 0x28: the
// allocation before its constructor 0x8CFBA0 pushes 40. Base C_Base (RTTI);
// vftable 0xB38F50, 3 slots. Member offsets and types are the constructor's
// stores only: an attribute-name lookup result (call 0x008CBD80) is a const
// char*, an atoi result an int, fst/fstp a float, a byte store an unsigned
// char; dwords it only zeroes stay unsigned.
#include "NXU/C_Base.h"
#include <stddef.h>

namespace NXU {
class C_LibraryPhysicsScenes : public C_Base {
public:
  virtual ~C_LibraryPhysicsScenes();
  virtual int GetKind();          // slot 1
  virtual void setText(int, int); // slot 2
  unsigned m18;                   // +0x18 ctor 0x8CFBA0
  unsigned m1C;                   // +0x1C ctor 0x8CFBA0
  unsigned m20;                   // +0x20 ctor 0x8CFBA0
  char pad_0024[0x4];             // +0x24 to the proven end
};
typedef char C_LibraryPhysicsScenes_size[sizeof(C_LibraryPhysicsScenes) == 0x28
                                             ? 1
                                             : -1];
} // namespace NXU
