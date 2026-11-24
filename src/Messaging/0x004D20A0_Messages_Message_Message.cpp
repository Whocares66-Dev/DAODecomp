#include "Messages/Message.h"
// Candidate for 0x004D20A0 Messages::Message::~Message. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.


// FUNCTION: 0x004D20A0
Messages::Message::~Message()
{
    --s_instanceCount;
}
