#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Message.h"

// FUNCTION: 0x00474FD0
Messages::MessageFactoryEntry::~MessageFactoryEntry()
{
    if (prototype != 0)
    {
        delete prototype;
    }
}
