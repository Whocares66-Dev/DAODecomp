#pragma once
// OC3Ent::Face::FxMemoryAllocationPolicy: FaceFX's allocator-hook record
// (statically linked; constructor 0x00A08470). No virtual functions and no
// RTTI. The constructor (`ret 0x14`, five arguments) stores them in order: a
// dword at +0x00, a byte at +0x04, then dwords at +0x08, +0x0C and +0x10. What
// they mean is not shown by the exe (the constructor only copies them), so the
// members keep offset names; the class's total size is not proven (nothing
// allocates or embeds one in the matched code).
#include <stddef.h>

namespace OC3Ent {
namespace Face {
class FxMemoryAllocationPolicy {
public:
  typedef void *(__cdecl *Allocate)(size_t);
  typedef void(__cdecl *Free)(void *, size_t);

  FxMemoryAllocationPolicy(unsigned int kind, unsigned char usePools,
                           Allocate allocate, Allocate allocateDebug,
                           Free free); // 0x00A08470
  ~FxMemoryAllocationPolicy();         // folded Stub::NoOp (0x005BDCF0)

  unsigned int unk00;  // +0x00
  unsigned char unk04; // +0x04
  Allocate unk08;      // +0x08
  Allocate unk0C;      // +0x0C
  Free unk10;          // +0x10
};
} // namespace Face
} // namespace OC3Ent
typedef char OC3Ent__Face__FxMemoryAllocationPolicy_off_unk04
    [offsetof(OC3Ent::Face::FxMemoryAllocationPolicy, unk04) == 0x4 ? 1 : -1];
typedef char OC3Ent__Face__FxMemoryAllocationPolicy_off_unk08
    [offsetof(OC3Ent::Face::FxMemoryAllocationPolicy, unk08) == 0x8 ? 1 : -1];
typedef char OC3Ent__Face__FxMemoryAllocationPolicy_off_unk10
    [offsetof(OC3Ent::Face::FxMemoryAllocationPolicy, unk10) == 0x10 ? 1 : -1];
