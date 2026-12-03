#include "ECInput/Event.h"

// The folded body of the four-dword clear (Stub::ZeroDwords_0_4_8_C).
// FUNCTION: 0x008A30B0
ECInput::Event::Event() : timestamp(0), sequence(0)
{
}

// FUNCTION: 0x00880520
ECInput::Event::Event(unsigned int *word, unsigned int *state, unsigned int timestamp, unsigned int sequence)
    : key(word, state)
{
    this->timestamp = timestamp;
    this->sequence = sequence;
}

// FUNCTION: 0x00880550
InputMapper::KeyWord ECInput::Event::GetKeyWord() const
{
    return key;
}
