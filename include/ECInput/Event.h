#pragma once
// Some includers temporarily rename InputMapper around this header.
#pragma push_macro("InputMapper")
#undef InputMapper
#include "InputMapper/KeyWord.h"

namespace ECInput
{
struct Event
{
  public:
    InputMapper::KeyWord key;
    unsigned int timestamp;
    unsigned int sequence;
    InputMapper::KeyWord GetKeyWord() const;           // 0x00880550 (folded code)
    unsigned int *GetKeyWord(unsigned int *out) const; // 0x00880550 (folded code)
    Event();
    Event(unsigned int *word, unsigned int *state, unsigned int timestamp, unsigned int sequence);
};
} // namespace ECInput
#pragma pop_macro("InputMapper")
