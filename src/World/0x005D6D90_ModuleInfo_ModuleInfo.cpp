#include "ModuleInfo.h"

// FUNCTION: 0x005D6D90
ModuleInfo::ModuleInfo(const ECBase::ECString& name, const ECBase::ECString& displayName, const ECBase::ECString& description)
    : name(name), displayName(displayName), description(description)
{
    AddNamedMember(L"Name", &this->name);
    AddNamedMember(L"DisplayName", &this->displayName);
    AddNamedMember(L"Description", &this->description);
}
