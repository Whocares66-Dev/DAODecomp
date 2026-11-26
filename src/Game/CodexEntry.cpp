#include "CodexEntry.h"

// From src/Game/0x006F2810_CodexEntry_CodexEntry.cpp
// FUNCTION: 0x006F2810
CodexEntry::CodexEntry(const ECBase::ECString& rr, const TlkString& nm)
    : resRef(rr), name(nm), index(0), locked(true), updated(false),
      descriptions(ECBase::ECDynArray<SmartData::Attribute<TlkString> >(0))
{
    AddNamedMember(L"ResRef", &resRef);
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Locked", &locked);
    AddNamedMember(L"Updated", &updated);
    AddNamedMember(L"Index", &index);
    AddNamedMember(L"Descriptions", &descriptions);
}

// From src/Game/0x006F2B80_CodexEntry_CodexEntry.cpp
// FUNCTION: 0x006F2B80 CodexEntry::~CodexEntry
void EmitCodexEntryDestructor(CodexEntry* object)
{
    object->CodexEntry::~CodexEntry();
}
