#include "PCH/WorldPCH.h"
#include <ModuleInfo.h>
#include "CClientOptions.h"
#include "ECFileAccess/FileAccess.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"

// From src/World/0x005D6D90_ModuleInfo_ModuleInfo.cpp
// FUNCTION: 0x005D6D90
ModuleInfo::ModuleInfo(const ECBase::ECString &name, const ECBase::ECString &displayName,
                       const ECBase::ECString &description)
    : name(name), displayName(displayName), description(description)
{
    AddNamedMember(L"Name", &this->name);
    AddNamedMember(L"DisplayName", &this->displayName);
    AddNamedMember(L"Description", &this->description);
}

// From src/World/0x005D6F90_ModuleInfo_ModuleInfo.cpp
// FUNCTION: 0x005D6F90 ModuleInfo::~ModuleInfo
void EmitModuleInfoDestructor(ModuleInfo *object)
{
    object->ModuleInfo::~ModuleInfo();
}
