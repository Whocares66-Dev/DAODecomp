#include "PartyPickerEntry.h"

template <> __declspec(noalias) SmartData::Attribute<unsigned int>::Attribute(const unsigned int &) throw();

template <> __declspec(noalias) SmartData::Attribute<int>::Attribute(const int &) throw();
template <>
__declspec(noalias) SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Attribute(
    CCCreature *const &) throw();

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
