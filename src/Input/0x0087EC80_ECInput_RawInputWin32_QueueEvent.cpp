// Candidate for 0x0087EC80 ECInput::RawInputWin32::QueueEvent.

namespace std {
template<class T>
struct vector {
    void push_back(const T* value);
};
}

namespace ECInput {
struct KeyEvent { unsigned int word; unsigned int state; unsigned int timestamp; unsigned int sequence; };

class RawInputWin32 {
public:
    void QueueEvent(unsigned int word, unsigned int state, unsigned int timestamp, unsigned int sequence);
    char pad0[0x150];
    std::vector<KeyEvent> windowKeyEvents;
};
}

// FUNCTION: 0x0087EC80
void ECInput::RawInputWin32::QueueEvent(unsigned int word, unsigned int state, unsigned int timestamp, unsigned int sequence)
{
    windowKeyEvents.push_back((const KeyEvent*)&word);
}
