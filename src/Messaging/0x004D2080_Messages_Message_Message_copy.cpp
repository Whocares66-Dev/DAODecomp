#include "Messages/Message.h"
// Candidate for 0x004D2080 Messages::Message::Message_copy. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.


// FUNCTION: 0x004D2080
Messages::Message::Message(const Message& other)
{
    ++s_instanceCount;
}
