// Candidate for 0x00413840 ECInput::RawInputWin32::SetPendingEvent.

#include "ECInput/Event.h"  // verified class header (tools/adopt.py)
namespace ECInput {


class RawInputWin32 {
public:
    void SetPendingEvent(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
    char pad0[0x2a];
    bool pendingEventSet;
    struct {
        unsigned int word;
        unsigned int state;
        unsigned int timestamp;
        unsigned int sequence;
    } pendingEvent;
};
}

// FUNCTION: 0x00413840
void ECInput::RawInputWin32::SetPendingEvent(unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    pendingEvent.word = a;
    pendingEvent.state = b;
    pendingEvent.timestamp = c;
    pendingEvent.sequence = d;
    pendingEventSet = true;
}
