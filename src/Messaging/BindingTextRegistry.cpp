#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "GUI/InvokeCallbackMessage.h"

Messages::Message *Messages::BindingTextRegistry::CreateByHash(unsigned int hash)
{
    BindingTextEntries::iterator it = entries.find(hash);
    if (it != entries.end())
    {
        return it->second.create();
    }
    return 0;
}

// FUNCTION: 0x00611A20 Messages::BindingTextRegistry::RegisterBindingText<GUI::InvokeCallbackMessage>
template void Messages::BindingTextRegistry::RegisterBindingText<GUI::InvokeCallbackMessage>(
    const ECBase::ECString &name);

// FUNCTION: 0x00606F30 Messages::BindingTextEntry::~BindingTextEntry
