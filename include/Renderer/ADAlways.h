#pragma once
// Renderer::ADAlways: the affinity directive that matches every node. Base
// Renderer::IAffinityDirective (RTTI). No members. sizeof 4: the creator
// CreateAffinityDirective (0x0046E790 jump table, case at 0x0046E7A4) pushes 4
// for the allocator 0x00413660 and stores the vftable 0x00AE80E0 into the
// result (0x0046E7B6). vftable 0x00AE80E0 (5 slots, through RTTI): 0
// IAffinityDirective's scalar deleting destructor 0x0046E700 (inherited), 1
// Matches = Stub::ReturnTrue_4 0x00722AE0, 2 vf08 = Stub::ReturnTrue
// 0x004137C0, 3 Merge = Stub::NoOp_4 0x00455850, 4 GetKind = Stub::ReturnZero
// 0x004137B0 (all folded stubs).
#include "Renderer/IAffinityDirective.h"

namespace Renderer
{
class ADAlways : public IAffinityDirective
{
  public:
    virtual bool Matches(void *node)
    {
        return true;
    } // slot 1
    virtual void vf08()
    {
    } // slot 2: the exe's body returns true (ReturnTrue
      // 0x004137C0); the base declares void
    virtual void Merge(void *other)
    {
    } // slot 3
    virtual int GetKind()
    {
        return 0;
    } // slot 4
};
} // namespace Renderer
typedef char Renderer__ADAlways_size[sizeof(Renderer::ADAlways) == 4 ? 1 : -1];
