#include "PartyPickerEntry.h"

// PartyPickerEntry declares no destructor: the compiler-generated one (no
// vftable stores, as in the exe) is emitted here.

// From src/GUI/0x00630B80_PartyPickerEntry_PartyPickerEntry.cpp

template <>
__declspec(noalias) SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Attribute(
    CCCreature *const &) throw();

template <>
inline __declspec(noinline) CCCreature *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Get() const
    throw()
{
    return this->value;
}

template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<CCCreature *,
                                                                  SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt((int)Get(), &result);
    return result;
}

// FUNCTION: 0x00630B80
PartyPickerEntry::PartyPickerEntry()
    : id(0), tag(ECBase::ECString()), wantState(0), name(LocString()), creature((CCCreature *)0)
{
    AddNamedMember(L"ObjectID", &id);
    AddNamedMember(L"Tag", &tag);
    AddNamedMember(L"State", &wantState);
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Creature", &creature);
}

// FUNCTION: 0x00630EA0 PartyPickerEntry::~PartyPickerEntry
void EmitPartyPickerEntryDestructor(PartyPickerEntry *object)
{
    object->PartyPickerEntry::~PartyPickerEntry();
}
