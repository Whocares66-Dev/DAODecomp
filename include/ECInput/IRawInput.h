#pragma once

namespace ECInput
{
class IRawInput
{
  public:
    virtual ~IRawInput()
    {
    }
    virtual void Poll(void *sink) = 0;
    virtual void GetInputState(unsigned int *word, void *out) = 0;
    virtual bool Acquire()
    {
        return true;
    }
};
} // namespace ECInput
