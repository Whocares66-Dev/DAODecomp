#pragma once
// OC3Ent::Face::FxMemoryAllocationPolicy: FaceFX's allocator-hook record
// (statically linked; constructor 0x00A08470). No virtual functions and no
// RTTI. The constructor (`ret 0x14`, five arguments) stores them in order: a
// dword at +0x00, a byte at +0x04, then dwords at +0x08, +0x0C and +0x10. What
// they mean is not shown by the exe (the constructor only copies them), so the
// members keep offset names; the class's total size is not proven (nothing
// allocates or embeds one in the matched code).
#include <stddef.h>

namespace OC3Ent
{
namespace Face
{
class FxMemoryAllocationPolicy
{
  public:
    typedef void *(__cdecl *Allocate)(size_t);
    typedef void(__cdecl *Free)(void *, size_t);

    FxMemoryAllocationPolicy(unsigned int kind, unsigned char usePools, Allocate allocate, Allocate allocateDebug,
                             Free free); // 0x00A08470
    ~FxMemoryAllocationPolicy();         // folded Stub::NoOp (0x005BDCF0)

    unsigned int allocationType;  // +0x00
    unsigned char useMemoryPools; // +0x04
    Allocate userAllocate;        // +0x08
    Allocate userAllocateDebug;   // +0x0C
    Free userFree;                // +0x10
};
} // namespace Face
} // namespace OC3Ent
typedef char OC3Ent__Face__FxMemoryAllocationPolicy_off_useMemoryPools
    [offsetof(OC3Ent::Face::FxMemoryAllocationPolicy, useMemoryPools) == 0x4 ? 1 : -1];
typedef char OC3Ent__Face__FxMemoryAllocationPolicy_off_userAllocate
    [offsetof(OC3Ent::Face::FxMemoryAllocationPolicy, userAllocate) == 0x8 ? 1 : -1];
typedef char OC3Ent__Face__FxMemoryAllocationPolicy_off_userFree
    [offsetof(OC3Ent::Face::FxMemoryAllocationPolicy, userFree) == 0x10 ? 1 : -1];

// Free functions defined in FxMemoryAllocationPolicy.cpp, declared here once for all users.
namespace OC3Ent
{
namespace Face
{
class FxMemoryAllocationPolicy;
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void * FUN_00A084C0(unsigned int);
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void FUN_00A084D0(void *, unsigned int);
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void FUN_00A08650(const FxMemoryAllocationPolicy *);
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void FUN_00A08590();
} // namespace Face
} // namespace OC3Ent
