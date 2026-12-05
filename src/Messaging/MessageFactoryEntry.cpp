#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"

// Instantiate destruction so this object emits the shared destructor.
// FUNCTION: 0x00474FD0 Messages::MessageFactoryEntry::~MessageFactoryEntry
template void std::_Destroy(Messages::MessageFactoryEntry *);
