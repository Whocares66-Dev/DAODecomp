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
    // The debug allocator also takes the allocating system's name; the exe's three implementations
    // (0x00A084C0, FacialAnimationManager::AllocateDebug 0x0084C620, 0x0041CDD0) read only the size and
    // call the plain allocator with a normal call, not a sibling jump: VC8 jumps only when the callee's
    // argument block is the caller's size.
    typedef void *(__cdecl *AllocateDebug)(size_t, const char *);
    typedef void(__cdecl *Free)(void *, size_t);

    FxMemoryAllocationPolicy(unsigned int kind, unsigned char usePools, Allocate allocate, AllocateDebug allocateDebug,
                             Free free); // 0x00A08470
    ~FxMemoryAllocationPolicy();         // folded Stub::NoOp (0x005BDCF0)

    unsigned int allocationType;  // +0x00
    unsigned char useMemoryPools; // +0x04
    Allocate userAllocate;        // +0x08
    AllocateDebug userAllocateDebug; // +0x0C
    Free userFree;                // +0x10
};
} // namespace Face
} // namespace OC3Ent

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
void *FUN_00A084C0(unsigned int size, const char *system);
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
