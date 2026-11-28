#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Message.h"

// Second out-of-line copy of MessageFactoryEntry::~MessageFactoryEntry in DAOrigins.exe.
// FUNCTION: 0x00606F30
Messages::MessageFactoryEntry::~MessageFactoryEntry()
{
    if (prototype != 0)
    {
        delete prototype;
    }
}
