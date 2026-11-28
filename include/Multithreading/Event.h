#pragma once

namespace Multithreading
{
class Event
{
  public:
    Event(unsigned char, unsigned char);
    ~Event();
    bool Reset();
    bool Wait(unsigned int timeoutMs);
    bool Set();

    void *handle;
};
} // namespace Multithreading
