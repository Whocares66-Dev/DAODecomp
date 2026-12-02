#include "ECInput/Event.h"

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
