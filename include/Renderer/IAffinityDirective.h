#pragma once

namespace Renderer
{
class IAffinityDirective
{
  public:
    virtual ~IAffinityDirective() {} // slot 0, 0x0046E700
    virtual bool Matches(void *node) = 0;
    virtual bool vf08() = 0; // slot 2: Stub::ReturnTrue or Stub::ReturnFalse in every directive
    virtual void Merge(void *other); /* new slot 3, not yet matched, named after
                                        Renderer::ADAttributeAffinity::Merge */
    virtual int GetKind();           // new slot 4, matched, 0x00564940
};
} // namespace Renderer
