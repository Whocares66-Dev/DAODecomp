#pragma once

namespace ECInput
{
class IRawInput
{
  public:
    virtual ~IRawInput();
    virtual void Poll(void *sink) = 0;
    virtual void GetInputState(unsigned int *word, void *out) = 0;
    virtual bool Acquire()
    {
        return true;
    }
};
#ifndef ECINPUT_IRAWINPUT_OUT_OF_LINE
inline IRawInput::~IRawInput()
{
}
#endif
} // namespace ECInput
