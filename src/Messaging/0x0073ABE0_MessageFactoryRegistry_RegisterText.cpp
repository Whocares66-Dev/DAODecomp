#include "CharGenSelectAppearanceAndSoundSetMessage.h"
#include "MessageFactoryEntries.h"

// FUNCTION: 0x0073ABE0
template<> void MessageFactoryRegistry::RegisterText<CharGenSelectAppearanceAndSoundSetMessage>(const std::wstring& name)
{
    RegisterFactoryText(entries, CharGenSelectAppearanceAndSoundSetMessage::Create, name);
}
