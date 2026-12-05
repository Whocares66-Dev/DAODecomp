// Script backend entry points on their owning classes.
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

#include "CAppearance.h"
#include "CCCombatData.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCPlayer.h"
#include "CClientExoApp.h"
#include "CGameEffect.h"
#include "CScriptEvent.h"
#include "CItem.h"
#include "CCItem.h"
#include "CommandParameterBlock.h"
#include "CRules.h"
#include "CScriptLocation.h"
#include "Command.h"
#include "CooldownEntry.h"
#include "CooldownManager.h"
#include "CreatureAbilities.h"
#include "EclipseGame.h"
#include "Equipment.h"
#include "GUI/GUILoading.h"
#include "MessageRegistry.h"
#include "OnlineFeatures.h"
#include "QuickslotEntry.h"
#include "ScriptVariableTable.h"
#include "SetFullScreenGUIMessage.h"
#include "SlotItemLocation.h"
#include "WorldMap.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "SmartData/Attribute.h"
#include "CCParty.h"

// Out of line in the exe (the folded getter 0x0053CC40); its body is visible to
// the unit, so the ability id stays in edi across the calls.
template <>
inline __declspec(noinline) CCCreatureStats *SmartData::Attribute<CCCreatureStats *,
                                                                  SmartData::PointerMemberLookup>::Get() const throw()
{
    return this->value;
}
#include "CVirtualMachine.h"
#include "ClientScriptCommand.h"
#pragma intrinsic(_ReadWriteBarrier)

extern const int DAT_00B5940C;
extern ECBase::ECString g_emptyString;
extern CRules *g_rules;

template __declspec(noinline) CScriptEvent::ResourceName *ECBase::ECDynArray<CScriptEvent::ResourceName>::GetOrDefault(
    unsigned int);
template __declspec(noinline) void std::vector<CScriptEvent::ResourceName>::resize(size_type);

// FUNCTION: 0x004C38E0
ECBase::ECString &ECBase::ECString::ToUpperAscii(ECString &out) const
{
    out.resize(size());
    for (size_type i = 0; i < size(); ++i)
    {
        wchar_t c = (*this)[i];
        if (static_cast<unsigned short>(c - L'a') <= L'z' - L'a')
            c -= L'a' - L'A';
        out[i] = c;
    }
    return out;
}

// FUNCTION: 0x004C3A50
ECBase::ECString &ECBase::ECString::ToLowerAscii(ECString &out) const
{
    out.resize(size());
    for (size_type i = 0; i < size(); ++i)
    {
        wchar_t c = (*this)[i];
        if (static_cast<unsigned short>(c - L'A') <= L'Z' - L'A')
            c += L'a' - L'A';
        out[i] = c;
    }
    return out;
}

// FUNCTION: 0x00652730
void GUI::GUILoading::ForScript_SetLoadHint(LocString *hint)
{
    hint->CopyTo(GUILoading_data.GetValueAddress());
    GUILoading_data.NotifyObservers();
}

// FUNCTION: 0x0069CF90
void CScriptEvent::ForScript_SetEventResource(unsigned int index, ECBase::ECString *value)
{
    if (resourceNames == 0)
        resourceNames = new ECBase::ECDynArray<ResourceName>(0);
    ECBase::ECDynArray<ResourceName> *names = resourceNames;
    if (names != 0)
    {
        if (index >= names->InlineSize())
            names->resize(index + 1);
        ResourceName *name = resourceNames->GetOrDefault(index);
        *name = *value;
    }
}

bool IsLogSuppressed();

// From src/Scripting/0x006D9070_ClientScriptCommand_ADDABILITY.cpp
