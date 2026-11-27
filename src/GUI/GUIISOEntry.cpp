#include "GUIISOEntry.h"

// FUNCTION: 0x0061B1F0
GUIISOEntry::~GUIISOEntry() {}

// FUNCTION: 0x0061BD50
GUIISOEntry::GUIISOEntry(void* isoCode, void* displayName)
    : name(ECBase::ECString()), m80(ECBase::ECString())
{
    AddNamedMember(L"ISOCode", &name);
    AddNamedMember(L"Name", &m80);
    name.Set(*static_cast<const ECBase::ECString*>(isoCode));
    m80.Set(*static_cast<const ECBase::ECString*>(displayName));
}
