#pragma once

namespace Fesl
{

// Abstract interface at 0x00AE1A8C: the deleting destructor and a pure slot.
class FeslUnknown_0041D440
{
  public:
    // Inline: the exe has no standalone body, only the scalar deleting destructor 0x0041D440.
    virtual ~FeslUnknown_0041D440()
    {
    }
    virtual void vf04(int value) = 0;
};

} // namespace Fesl
