// The original translation unit of the object 0x0075AA50..0x0075BC40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "Ability.h"
#include "AbilityGUIInfo.h"
#include "Journal.h"

// Defined in src/Game/CCCreatureTextHelpers.cpp (0x006BFB00) and src/Data/FreeFunctions.cpp (0x004A1CA0).
template <> ECBase::ECString SmartData::Attribute<Ability *, SmartData::PointerMemberLookup>::GetText();
template <> ECBase::ECString SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetText();

namespace
{
__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

// FUNCTION: 0x0075AA50
Ability::~Ability()
{
}

// FUNCTION: 0x0075AC60
AbilityGUIInfo::~AbilityGUIInfo()
{
}

template <>
inline __declspec(noinline) SmartData::Attribute<int>::Attribute(const int &value) throw() : InternalStorage<int>(value)
{
}

// FUNCTION: 0x0075AD40
Ability::Ability()
    : abilityId(0u), m068(0u), m078(0u), m088(0u), m098(false), m0A8(ECBase::ECString()), m0D0(ECBase::ECString()),
      m0F8(0u), m108(0u), m118(0.0f), m128(0.0f), m138(0.0f), m148(0.0f), m158((Ability *)0), m168(-1), m178(0),
      m188(-1), m198(-1), m1A8(0), type(-1), m1C8(-1), m1D8(-1), m1E8(-1), m1F8(0)
{
    AddNamedMember(L"ID", &abilityId);
    AddNamedMember(L"AbilityType", &m068);
    AddNamedMember(L"UseType", &m078);
    AddNamedMember(L"ShowInChargen", &m088);
    AddNamedMember(L"RequiresCombatTraining", &m098);
    AddNamedMember(L"Name", &m0A8);
    AddNamedMember(L"Icon", &m0D0);
    AddNamedMember(L"Conditions", &m0F8);
    AddNamedMember(L"ConditionMode", &m108);
    AddNamedMember(L"Cooldown", &m118);
    AddNamedMember(L"Cost", &m128);
    AddNamedMember(L"CostUpkeep", &m138);
    AddNamedMember(L"CostPerHit", &m148);
    AddNamedMember(L"PrereqAbility", &m158);
    AddNamedMember(L"PrereqAbilityID", &m168);
    AddNamedMember(L"PrereqLevel", &m178);
    AddNamedMember(L"PrereqAttributeID", &m188);
    AddNamedMember(L"PrereqAttributeValue", &m198);
    AddNamedMember(L"Speed", &m1A8);
    AddNamedMember(L"GUIType", &type);
    AddNamedMember(L"NameStrRef", &m1C8);
    if (false)
    {
        ECBase::ECString(L"unused");
    }
    AddNamedMember(L"DescStrRef", &m1D8);
    AddNamedMember(L"TooltipStrRef", &m1E8);
    AddNamedMember(L"Rank", &m1F8);
}

// FUNCTION: 0x0075B940
AbilityGUIInfo::AbilityGUIInfo() : attr58(0), attr68(0), attr78(0), attr88(0), attr98(0)
{
    RegisterMember(this, L"AbilityTemplate", &attr58);
    RegisterMember(this, L"Row", &attr68);
    RegisterMember(this, L"Column", &attr78);
    RegisterMember(this, L"DisplayState", &attr88);
    RegisterMember(this, L"AbilityInstance", &attr98);
}

// FUNCTION: 0x0075BC10
ECBase::ECString Journal::GetStoryPlotResRef()
{
    return storyPlot;
}
