#pragma once

namespace Fesl
{

// Abstract interface at 0x00AE1A8C: the deleting destructor and a pure slot.
class IdleListener
{
  public:
    IdleListener()
    {
    }
    // Inline: the exe has no standalone body, only the scalar deleting destructor 0x0041D440.
    virtual ~IdleListener()
    {
    }
    virtual void Idle(int now) = 0; // slot 1: called by ServiceHubImpl::Idle (0x0042D310) with the tick
};

} // namespace Fesl
