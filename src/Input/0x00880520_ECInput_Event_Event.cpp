// Candidate for 0x00880520 ECInput::Event::Event.

namespace InputMapper {
class KeyWord {
public:
    int unk0;
    int unk4;
    KeyWord(const unsigned int* first, const unsigned int* second);
};
}

namespace ECInput {
class Event {
public:
    InputMapper::KeyWord key;
    unsigned int timestamp;
    unsigned int sequence;
    Event(unsigned int* word, unsigned int* state, unsigned int timestamp, unsigned int sequence);
};
}

// FUNCTION: 0x00880520
ECInput::Event::Event(unsigned int* word, unsigned int* state, unsigned int timestamp, unsigned int sequence)
    : key(word, state)
{
    this->timestamp = timestamp;
    this->sequence = sequence;
}
