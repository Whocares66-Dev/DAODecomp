#pragma once
#include "Input/StateAnswer.h"
#include "InputWord.h"

namespace ECInput
{
class IRawInput
{
  public:
    virtual ~IRawInput()
    {
    }
    virtual void Poll(void *sink) = 0;
    virtual void GetInputState(InputWord *word, Input::StateAnswer *out) = 0;
    virtual bool Acquire()
    {
        return true;
    }
};
} // namespace ECInput
