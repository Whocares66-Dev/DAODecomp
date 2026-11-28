#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include <new>
#include "ECBase/ECDynArray.h"

// From
// src/Data/0x004AB9F0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x004AB9F0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCInstalledContent *> >::GetValue()
{
    PRCInstalledContent *obj = *(PRCInstalledContent **)view->GetOrDefault(index);
    if (obj != 0)
        return (char *)obj + 0x1c;
    return 0;
}

// From
// src/Data/0x004ABB80_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x004ABB80
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCDownloadingContent *> >::GetValue()
{
    PRCDownloadingContent **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x004ABD10_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x004ABD10
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCOffer *> >::GetValue()
{
    PRCOffer **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x005D84F0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x005D84F0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ModuleInfo *> >::GetValue()
{
    ModuleInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x0060FDA0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x0060FDA0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> >::GetValue()
{
    unsigned int i = (unsigned int)index;
    ECBase::ECDynArray<GUI::HighlightInfo *> *a = view;
    GUI::HighlightInfo **p;
    p = a->GetOrDefault(i);
    GUI::HighlightInfo *v = *p;
    if (v != 0)
        return (char *)v + 0x1c;
    return 0;
}

// From
// src/Data/0x0061C260_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x0061C260
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry *> >::GetValue()
{
    GUIISOEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x00624AC0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x00624AC0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >::GetValue()
{
    unsigned int i = (unsigned int)index;
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *a = view;
    GUI::GUIScreenshotInfo **p;
    p = a->GetOrDefault(i);
    GUI::GUIScreenshotInfo *v = *p;
    if (v != 0)
        return (char *)v + 0x1c;
    return 0;
}

// From
// src/Data/0x00624C70_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x00624C70
template <>
void *SmartData::PointerArrayMemberIteratorImpl<
    ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >::GetValue()
{
    GUI::GUICommunityFeatures::tagFilterData **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006288E0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006288E0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> >::GetValue()
{
    Alert **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x0062B750_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x0062B750
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance *> >::GetValue()
{
    AbilityInstance **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x0062B910_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x0062B910
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityGUIInfo *> >::GetValue()
{
    AbilityGUIInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x00631C80_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x00631C80
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> >::GetValue()
{
    CCCreature **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x34);
    return (void *)0;
}

// From
// src/Data/0x00632430_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x00632430
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyPickerEntry *> >::GetValue()
{
    PartyPickerEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006325C0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006325C0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyMemberApproval *> >::GetValue()
{
    PartyMemberApproval **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x0068EE10_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x0068EE10
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Response *> >::GetValue()
{
    Response **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x00693870_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x00693870
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Tutorial *> >::GetValue()
{
    Tutorial **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006A4750_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006A4750
template <> void *SmartData::PointerArrayMemberIteratorImpl<Equipment>::GetValue()
{
    return location->GetItemAttributeByIndex(index);
}

// From
// src/Data/0x006AEEA0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006AEEA0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCreatureAttribute *> >::GetValue()
{
    CCreatureAttribute **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006AF030_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006AF030
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank *> >::GetValue()
{
    ClassRank **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006AF1F0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006AF1F0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo *> >::GetValue()
{
    EffectGUIInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006CD940_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006CD940
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<SaveFileInfo *> >::GetValue()
{
    SaveFileInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006CDB00_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006CDB00
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo *> >::GetValue()
{
    HeroInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006EECD0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006EECD0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<JournalEntry *> >::GetValue()
{
    JournalEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006EEE60_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006EEE60
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup *> >::GetValue()
{
    PlotGroup **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006EEFF0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006EEFF0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexGroup *> >::GetValue()
{
    CodexGroup **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006EF1F0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006EF1F0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationRecord *> >::GetValue()
{
    ConversationRecord **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006EF840_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006EF840
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ChanterEntry *> >::GetValue()
{
    ChanterEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006EF9D0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006EF9D0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexEntry *> >::GetValue()
{
    CodexEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006EFB60_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006EFB60
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationLine *> >::GetValue()
{
    ConversationLine **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006EFCF0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006EFCF0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> >::GetValue()
{
    CCObject **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x34);
    return (void *)0;
}

// From
// src/Data/0x006EFE80_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006EFE80
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotTip *> >::GetValue()
{
    PlotTip **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x006FD450_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x006FD450
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ArmyInfo *> >::GetValue()
{
    ArmyInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From src/Data/0x007267D0_SmartData_PointerArrayMemberIteratorImpl_IsValid.cpp
// FUNCTION: 0x007267D0
template <> int SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCInstalledContent *> >::IsValid()
{
    if (index >= 0)
    {
        ECBase::ECDynArray<PRCInstalledContent *> *a = view;
        int count = (int)a->size();
        if (index < count)
            return 1;
    }
    return 0;
}

// From
// src/Data/0x00726800_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x00726800
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient *> >::GetValue()
{
    GUI::Ingredient **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x007269C0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x007269C0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe *> >::GetValue()
{
    GUI::Recipe **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From src/Data/0x007293F0_SmartData_PointerArrayMemberIteratorImpl_IsValid.cpp
// FUNCTION: 0x007293F0
template <> int SmartData::PointerArrayMemberIteratorImpl<FilteredGroupedItemView>::IsValid()
{
    if (index >= 0)
    {
        if (index < view->GetEntryCount())
            return 1;
    }
    return 0;
}

// From
// src/Data/0x00729420_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x00729420
template <> void *SmartData::PointerArrayMemberIteratorImpl<FilteredGroupedItemView>::GetValue()
{
    return view->GetEntry(index);
}

// From
// src/Data/0x0072BAA0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x0072BAA0
template <>
void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetValue()
{
    GUI::TournamentScoreboardEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x0072C6D0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x0072C6D0
template <>
void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::GetValue()
{
    GUI::ChampionshipScoreboardEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x0072D360_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x0072D360
template <>
void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >::GetValue()
{
    GUI::GeneralScoreboardEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x00738D70_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x00738D70
template <>
void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >::GetValue()
{
    GUI::AppearanceSliderGroup **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x00738FF0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x00738FF0
template <>
void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >::GetValue()
{
    GUI::AppearanceSlider<float> **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From src/Data/0x0073F8F0_SmartData_PointerArrayMemberIteratorImpl_IsValid.cpp
// FUNCTION: 0x0073F8F0
template <> int SmartData::PointerArrayMemberIteratorImpl<Equipment>::IsValid()
{
    if (index >= 0)
    {
        if (index < location->ItemLocation::GetItemCount())
            return 1;
    }
    return 0;
}

// From
// src/Data/0x007AEA70_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x007AEA70
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyTacticEntry *> >::GetValue()
{
    PartyTacticEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x007B52D0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x007B52D0
template <>
void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >::GetValue()
{
    GUI::GUIPaperdoll::CharData **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x007C3EB0_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x007C3EB0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCWayPoint *> >::GetValue()
{
    CCWayPoint **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x34);
    return (void *)0;
}

// From
// src/Data/0x007C6A90_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x007C6A90
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapTravelPoint *> >::GetValue()
{
    MapTravelPoint **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// From
// src/Data/0x007C6D00_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x007C6D00
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapLocation *> >::GetValue()
{
    MapLocation **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x34);
    return (void *)0;
}

namespace SmartData
{
template <> int PointerArrayMemberIteratorImpl<Backpack>::IsValid()
{
    if (index >= 0)
    {
        if (index < location->GetItemCount())
            return 1;
    }
    return 0;
}
template <> void *PointerArrayMemberIteratorImpl<Backpack>::GetValue()
{
    return location->GetItemAttributeByIndex(index);
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityGUIInfo *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ArmyInfo *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCWayPoint *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCreatureAttribute *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ChanterEntry *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexEntry *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexGroup *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationLine *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationRecord *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <>
int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<JournalEntry *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapLocation *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapTravelPoint *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ModuleInfo *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCDownloadingContent *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCOffer *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyMemberApproval *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyPickerEntry *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyTacticEntry *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotTip *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Response *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<SaveFileInfo *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Tutorial *> >::IsValid()
{
    if (index >= 0)
    {
        int count = (int)view->size();
        if (index < count)
            return 1;
    }
    return 0;
}
template <> int PointerArrayMemberIteratorImpl<Inventory>::IsValid()
{
    if (index >= 0)
    {
        if (index < location->GetItemCount())
            return 1;
    }
    return 0;
}
template <> void *PointerArrayMemberIteratorImpl<Inventory>::GetValue()
{
    return location->GetItemAttributeByIndex(index);
}
template <> int PointerArrayMemberIteratorImpl<ItemRepository>::IsValid()
{
    if (index >= 0)
    {
        if (index < location->GetItemCount())
            return 1;
    }
    return 0;
}
template <> void *PointerArrayMemberIteratorImpl<ItemRepository>::GetValue()
{
    return location->GetItemAttributeByIndex(index);
}
template <> int PointerArrayMemberIteratorImpl<PlotItems>::IsValid()
{
    if (index >= 0)
    {
        if (index < location->GetItemCount())
            return 1;
    }
    return 0;
}
template <> void *PointerArrayMemberIteratorImpl<PlotItems>::GetValue()
{
    return location->GetItemAttributeByIndex(index);
}
} // namespace SmartData

// Force emission of each proven vftable and its RTTI.
void ConstructPointerArrayIterator0(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<Backpack>;
}
void ConstructPointerArrayIterator1(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityGUIInfo *> >;
}
void ConstructPointerArrayIterator2(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance *> >;
}
void ConstructPointerArrayIterator3(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> >;
}
void ConstructPointerArrayIterator4(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ArmyInfo *> >;
}
void ConstructPointerArrayIterator5(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> >;
}
void ConstructPointerArrayIterator6(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> >;
}
void ConstructPointerArrayIterator7(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCWayPoint *> >;
}
void ConstructPointerArrayIterator8(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCreatureAttribute *> >;
}
void ConstructPointerArrayIterator9(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ChanterEntry *> >;
}
void ConstructPointerArrayIterator10(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank *> >;
}
void ConstructPointerArrayIterator11(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexEntry *> >;
}
void ConstructPointerArrayIterator12(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexGroup *> >;
}
void ConstructPointerArrayIterator13(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationLine *> >;
}
void ConstructPointerArrayIterator14(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationRecord *> >;
}
void ConstructPointerArrayIterator15(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo *> >;
}
void ConstructPointerArrayIterator16(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >;
}
void ConstructPointerArrayIterator17(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >;
}
void ConstructPointerArrayIterator18(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >;
}
void ConstructPointerArrayIterator19(void *storage)
{
    new (storage)
        SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >;
}
void ConstructPointerArrayIterator20(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >;
}
void ConstructPointerArrayIterator21(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >;
}
void ConstructPointerArrayIterator22(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >;
}
void ConstructPointerArrayIterator23(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> >;
}
void ConstructPointerArrayIterator24(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient *> >;
}
void ConstructPointerArrayIterator25(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe *> >;
}
void ConstructPointerArrayIterator26(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >;
}
void ConstructPointerArrayIterator27(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry *> >;
}
void ConstructPointerArrayIterator28(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo *> >;
}
void ConstructPointerArrayIterator29(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<JournalEntry *> >;
}
void ConstructPointerArrayIterator30(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapLocation *> >;
}
void ConstructPointerArrayIterator31(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapTravelPoint *> >;
}
void ConstructPointerArrayIterator32(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ModuleInfo *> >;
}
void ConstructPointerArrayIterator33(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCDownloadingContent *> >;
}
void ConstructPointerArrayIterator34(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCInstalledContent *> >;
}
void ConstructPointerArrayIterator35(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCOffer *> >;
}
void ConstructPointerArrayIterator36(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyMemberApproval *> >;
}
void ConstructPointerArrayIterator37(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyPickerEntry *> >;
}
void ConstructPointerArrayIterator38(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyTacticEntry *> >;
}
void ConstructPointerArrayIterator39(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup *> >;
}
void ConstructPointerArrayIterator40(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotTip *> >;
}
void ConstructPointerArrayIterator41(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Response *> >;
}
void ConstructPointerArrayIterator42(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<SaveFileInfo *> >;
}
void ConstructPointerArrayIterator43(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Tutorial *> >;
}
void ConstructPointerArrayIterator44(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<Equipment>;
}
void ConstructPointerArrayIterator45(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<FilteredGroupedItemView>;
}
void ConstructPointerArrayIterator46(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<Inventory>;
}
void ConstructPointerArrayIterator47(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ItemRepository>;
}
void ConstructPointerArrayIterator48(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<PlotItems>;
}
