#pragma once
// OC3Ent::Face::FxAnimGroupNode: a node of the FxList of anim groups (the
// list's sentinel and its elements). No RTTI of its own (no vftable: the first
// word is FxAnimGroup's). Size 0x1C: the callers allocate `push 0x1C; call
// 0x00A08AC0` before Construct 0x0084E900 (sites 0x00A0C101, 0x00A0C137,
// 0x00A0A95x ...). Construct runs FxAnimGroup's constructor (0x00A0CC80, the
// 0x14-byte object at +0) and zeroes +0x14 and +0x18; the list code then stores
// the node's own address in both (0x00A0C11A, 0x00A0C126) for the sentinel.
#include "OC3Ent/Face/FxAnimGroup.h"

namespace OC3Ent
{
namespace Face
{
class FxAnimGroupNode
{
  public:
    FxAnimGroup group;     // +0x00 (0x14)
    FxAnimGroupNode *next; // +0x14 (FxList node order: element, next, prev;
                           // FxList::Remove 0x00A0A8A0)
    FxAnimGroupNode *prev; // +0x18

    FxAnimGroupNode() : next(0), prev(0)
    {
    }
    ~FxAnimGroupNode()
    {
    }
    __forceinline FxAnimGroupNode(const FxAnimGroup &value, FxAnimGroupNode *next, FxAnimGroupNode *prev)
        : group(value), next(next), prev(prev)
    {
    }
    static void CopyConstruct(FxAnimGroupNode *dest,
                              const FxAnimGroupNode &source); // 0x00A0A1A0
    static void __cdecl Construct(void *node);                // 0x0084E900 (library name): placement-constructs a node
};
typedef char FxAnimGroupNode_size_0x1C[sizeof(FxAnimGroupNode) == 0x1C ? 1 : -1];
} // namespace Face
} // namespace OC3Ent
