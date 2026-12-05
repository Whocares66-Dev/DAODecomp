#include "Messages/MessageFactoryRegistry.h"

// Instantiate destruction so this object emits the shared destructor.
// FUNCTION: 0x00474FD0 Messages::MessageFactoryEntry::~MessageFactoryEntry
template void std::_Destroy(Messages::MessageFactoryEntry *);

// BindingTextRegistry entry destructor in DAOrigins.exe.
// FUNCTION: 0x00606F30 Messages::BindingTextEntry::~BindingTextEntry
template void std::_Destroy(Messages::BindingTextEntry *);
