#include "PCH/DataPCH.h"
#include <sstream>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/Attribute.h"
#include "GUI/GUICommunityFeatures.h"
#include <windows.h>

namespace ECBase
{
template <>
__forceinline void ECDynArrayResizeDefault(
    std::vector<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase
// From src/Data/0x004A06C0_SmartData_StringToValue.cpp

namespace SmartData
{
template <class T> void __cdecl StringToValue(const ECBase::ECString &text, T *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

template <class T> void ValueToString(T *value, ECBase::ECString *outString)
{
    std::wstringstream ss;
    ss << *value;
    outString->Assign(ss.str().c_str());
}

} // namespace SmartData
// FUNCTION: 0x004A06C0 SmartData::StringToValue<short>
template void __cdecl SmartData::StringToValue<short>(const ECBase::ECString &text, short *value);

// From src/Data/0x004A0770_SmartData_ValueToString.cpp
// FUNCTION: 0x004A0770 SmartData::ValueToString<short>
template void SmartData::ValueToString<short>(short *value, ECBase::ECString *outString);

// From
// src/Data/0x004AB920_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class PRCInstalledContent;

// From
// src/Data/0x00631BB0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class CCCreature;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCCreature *> >::GetMemberName(
    ECBase::ECDynArray<CCCreature *> *array, unsigned int index);

// From
// src/Data/0x0062B840_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class AbilityGUIInfo;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityGUIInfo *> >::GetMemberName(
    ECBase::ECDynArray<AbilityGUIInfo *> *array, unsigned int index);

// From
// src/Data/0x0062B6B0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class AbilityInstance;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityInstance *> >::GetMemberName(
    ECBase::ECDynArray<AbilityInstance *> *array, unsigned int index);

// From
// src/Data/0x00628840_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class Alert;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Alert *> >::GetMemberName(
    ECBase::ECDynArray<Alert *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >::
    GetMemberName(ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> *array, unsigned int index);

namespace GUI
{
class GUIScreenshotInfo;

} // namespace GUI
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >::GetMemberName(
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *array, unsigned int index);

// From
// src/Data/0x0061C190_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class GUIISOEntry;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUIISOEntry *> >::GetMemberName(
    ECBase::ECDynArray<GUIISOEntry *> *array, unsigned int index);

namespace GUI
{
class HighlightInfo;

} // namespace GUI
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::HighlightInfo *> >::GetMemberName(
    ECBase::ECDynArray<GUI::HighlightInfo *> *array, unsigned int index);

// From
// src/Data/0x005D8420_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class ModuleInfo;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ModuleInfo *> >::GetMemberName(
    ECBase::ECDynArray<ModuleInfo *> *array, unsigned int index);

template <> void *ExplicitObjectIDMemberLookup<unsigned int>::GetMemberName(void *array, unsigned int index);

// From
// src/Data/0x004ABC40_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class PRCOffer;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCOffer *> >::GetMemberName(
    ECBase::ECDynArray<PRCOffer *> *array, unsigned int index);

// From
// src/Data/0x004ABAB0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class PRCDownloadingContent;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCDownloadingContent *> >::GetMemberName(
    ECBase::ECDynArray<PRCDownloadingContent *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCInstalledContent *> >::GetMemberName(
    ECBase::ECDynArray<PRCInstalledContent *> *array, unsigned int index);

// From
// src/Data/0x00632360_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class PartyPickerEntry;

namespace SmartData
{
template <> class IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry *> >
{
  public:
    void *GetMemberName(ECBase::ECDynArray<PartyPickerEntry *> *array, unsigned int index);
};

} // namespace SmartData

namespace GUI
{
class ChampionshipScoreboardEntry;

} // namespace GUI
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::GetMemberName(
    ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> *array, unsigned int index);

namespace GUI
{
class TournamentScoreboardEntry;

} // namespace GUI
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetMemberName(
    ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> *array, unsigned int index);

namespace GUI
{
class Recipe;

} // namespace GUI
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Recipe *> >::GetMemberName(
    ECBase::ECDynArray<GUI::Recipe *> *array, unsigned int index);

namespace GUI
{
class Ingredient;

} // namespace GUI
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Ingredient *> >::GetMemberName(
    ECBase::ECDynArray<GUI::Ingredient *> *array, unsigned int index);

// From
// src/Data/0x006FD3D0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class ArmyInfo;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ArmyInfo *> >::GetMemberName(
    ECBase::ECDynArray<ArmyInfo *> *array, unsigned int index);

// From
// src/Data/0x006EFDB0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class PlotTip;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PlotTip *> >::GetMemberName(
    ECBase::ECDynArray<PlotTip *> *array, unsigned int index);

// From
// src/Data/0x006EFC20_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class CCObject;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCObject *> >::GetMemberName(
    ECBase::ECDynArray<CCObject *> *array, unsigned int index);

// From
// src/Data/0x006EFA90_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class ConversationLine;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationLine *> >::GetMemberName(
    ECBase::ECDynArray<ConversationLine *> *array, unsigned int index);

// From
// src/Data/0x006EF900_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class CodexEntry;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexEntry *> >::GetMemberName(
    ECBase::ECDynArray<CodexEntry *> *array, unsigned int index);

// From
// src/Data/0x006EF770_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class ChanterEntry;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ChanterEntry *> >::GetMemberName(
    ECBase::ECDynArray<ChanterEntry *> *array, unsigned int index);

// From
// src/Data/0x006EF120_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class ConversationRecord;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationRecord *> >::GetMemberName(
    ECBase::ECDynArray<ConversationRecord *> *array, unsigned int index);

// From
// src/Data/0x006EEF20_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class CodexGroup;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexGroup *> >::GetMemberName(
    ECBase::ECDynArray<CodexGroup *> *array, unsigned int index);

// From
// src/Data/0x006EED90_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class PlotGroup;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PlotGroup *> >::GetMemberName(
    ECBase::ECDynArray<PlotGroup *> *array, unsigned int index);

// From
// src/Data/0x006EEC00_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class JournalEntry;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<JournalEntry *> >::GetMemberName(
    ECBase::ECDynArray<JournalEntry *> *array, unsigned int index);

// From
// src/Data/0x006CDA80_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class HeroInfo;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<HeroInfo *> >::GetMemberName(
    ECBase::ECDynArray<HeroInfo *> *array, unsigned int index);

// From
// src/Data/0x006CD870_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class SaveFileInfo;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<SaveFileInfo *> >::GetMemberName(
    ECBase::ECDynArray<SaveFileInfo *> *array, unsigned int index);

// From
// src/Data/0x006AF120_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class EffectGUIInfo;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo *> >::GetMemberName(
    ECBase::ECDynArray<EffectGUIInfo *> *array, unsigned int index);

// From
// src/Data/0x006AEF60_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class ClassRank;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank *> >::GetMemberName(
    ECBase::ECDynArray<ClassRank *> *array, unsigned int index);

// From
// src/Data/0x006AEDD0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class CCreatureAttribute;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute *> >::GetMemberName(
    ECBase::ECDynArray<CCreatureAttribute *> *array, unsigned int index);

// From
// src/Data/0x006A4770_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class Inventory;

template <>
void *SmartData::IndexedPointerMemberLookup<Inventory *>::GetMemberName(Inventory *array, unsigned int index);

// From
// src/Data/0x006A46A0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class Equipment;

template <>
void *SmartData::IndexedPointerMemberLookup<Equipment *>::GetMemberName(Equipment *array, unsigned int index);

// From
// src/Data/0x006937A0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class Tutorial;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Tutorial *> >::GetMemberName(
    ECBase::ECDynArray<Tutorial *> *array, unsigned int index);

// From
// src/Data/0x0068ED40_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class Response;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Response *> >::GetMemberName(
    ECBase::ECDynArray<Response *> *array, unsigned int index);

// From
// src/Data/0x006324F0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class PartyMemberApproval;

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyMemberApproval *> >::GetMemberName(
    ECBase::ECDynArray<PartyMemberApproval *> *array, unsigned int index);

template <>
__declspec(noinline) inline short SmartData::Attribute<short, SmartData::NoMemberLookup>::Get() const throw()
{
    return value;
}

// From src/Data/0x004A1D90_SmartData_Attribute_GetText.cpp
// FUNCTION: 0x004A1D90
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<short, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString result;
    short value = Get();
    SmartData::ValueToString<short>(&value, &result);
    return result;
}

// FUNCTION: 0x004AB920
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCInstalledContent *> >::GetMemberName(
    ECBase::ECDynArray<PRCInstalledContent *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x004ABAB0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCDownloadingContent *> >::GetMemberName(
    ECBase::ECDynArray<PRCDownloadingContent *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From
// src/Data/0x005D6400_SmartData_ExplicitObjectIDMemberLookup_GetMemberName.cpp
extern "C" int __cdecl atexit(void(__cdecl *func)(void));

// FUNCTION: 0x004ABC40
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCOffer *> >::GetMemberName(
    ECBase::ECDynArray<PRCOffer *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x005D6400
template <> void *ExplicitObjectIDMemberLookup<unsigned int>::GetMemberName(void *array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString *)&s_name)->IntToWide(index);
    return &s_name;
}

// From src/Data/0x005DAE50_SmartData_ArrayFromText.cpp
class ModuleInfo;

// FUNCTION: 0x005D8420
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ModuleInfo *> >::GetMemberName(
    ECBase::ECDynArray<ModuleInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x005DAE50 SmartData::ArrayFromText<ECBase::ECDynArray<ModuleInfo *>>
template void SmartData::ArrayFromText<ECBase::ECDynArray<ModuleInfo *> >(void *text,
                                                                          ECBase::ECDynArray<ModuleInfo *> *array);

// From src/Data/0x005E3C10_SmartData_ArrayFromText.cpp
// FUNCTION: 0x005E3C10 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString>>>
template void SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<
    ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > >(
    void *text,
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> > *values);

// From
// src/Data/0x0060FCD0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp

// From src/Data/0x005E4B20_SmartData_ArrayFromText.cpp
// FUNCTION: 0x005E4B20 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<int>>>
template void SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<
    int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > >(
    void *text, ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                        SmartData::ObserverNotification> > *values);

// FUNCTION: 0x0060FCD0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::HighlightInfo *> >::GetMemberName(
    ECBase::ECDynArray<GUI::HighlightInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From
// src/Data/0x006249F0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp

// FUNCTION: 0x0061C190
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUIISOEntry *> >::GetMemberName(
    ECBase::ECDynArray<GUIISOEntry *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006249F0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >::GetMemberName(
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From
// src/Data/0x00624BA0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
// FUNCTION: 0x00624BA0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >::
    GetMemberName(ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x00628840
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Alert *> >::GetMemberName(
    ECBase::ECDynArray<Alert *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0062B6B0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityInstance *> >::GetMemberName(
    ECBase::ECDynArray<AbilityInstance *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0062B840
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityGUIInfo *> >::GetMemberName(
    ECBase::ECDynArray<AbilityGUIInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x00631BB0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCCreature *> >::GetMemberName(
    ECBase::ECDynArray<CCCreature *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x00632360
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry *> >::GetMemberName(
    ECBase::ECDynArray<PartyPickerEntry *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString *)&s_name)->IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006324F0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyMemberApproval *> >::GetMemberName(
    ECBase::ECDynArray<PartyMemberApproval *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0068ED40
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Response *> >::GetMemberName(
    ECBase::ECDynArray<Response *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From src/Data/0x0069FC20_SmartData_operator.cpp
typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    ShortAttribute;

// FUNCTION: 0x006937A0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Tutorial *> >::GetMemberName(
    ECBase::ECDynArray<Tutorial *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

namespace SmartData
{
bool operator==(const ShortAttribute &a, const ShortAttribute &b)
{
    return SmartData::operator== <short>(a, b);
}

} // namespace SmartData
// FUNCTION: 0x0069FC20 SmartData::operator==<short>
template bool SmartData::operator==(const ShortAttribute &, const ShortAttribute &);

// FUNCTION: 0x006A46A0
template <>
void *SmartData::IndexedPointerMemberLookup<Equipment *>::GetMemberName(Equipment *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006A4770
template <>
void *SmartData::IndexedPointerMemberLookup<Inventory *>::GetMemberName(Inventory *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006AEDD0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute *> >::GetMemberName(
    ECBase::ECDynArray<CCreatureAttribute *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006AEF60
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank *> >::GetMemberName(
    ECBase::ECDynArray<ClassRank *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006AF120
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo *> >::GetMemberName(
    ECBase::ECDynArray<EffectGUIInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006CD870
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<SaveFileInfo *> >::GetMemberName(
    ECBase::ECDynArray<SaveFileInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006CDA80
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<HeroInfo *> >::GetMemberName(
    ECBase::ECDynArray<HeroInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006EEC00
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<JournalEntry *> >::GetMemberName(
    ECBase::ECDynArray<JournalEntry *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006EED90
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PlotGroup *> >::GetMemberName(
    ECBase::ECDynArray<PlotGroup *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006EEF20
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexGroup *> >::GetMemberName(
    ECBase::ECDynArray<CodexGroup *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006EF120
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationRecord *> >::GetMemberName(
    ECBase::ECDynArray<ConversationRecord *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006EF770
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ChanterEntry *> >::GetMemberName(
    ECBase::ECDynArray<ChanterEntry *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006EF900
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexEntry *> >::GetMemberName(
    ECBase::ECDynArray<CodexEntry *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006EFA90
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationLine *> >::GetMemberName(
    ECBase::ECDynArray<ConversationLine *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006EFC20
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCObject *> >::GetMemberName(
    ECBase::ECDynArray<CCObject *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006EFDB0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PlotTip *> >::GetMemberName(
    ECBase::ECDynArray<PlotTip *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From
// src/Data/0x00726700_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp

// FUNCTION: 0x006FD3D0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ArmyInfo *> >::GetMemberName(
    ECBase::ECDynArray<ArmyInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From
// src/Data/0x007268F0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp

// FUNCTION: 0x00726700
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Ingredient *> >::GetMemberName(
    ECBase::ECDynArray<GUI::Ingredient *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From
// src/Data/0x0072B9B0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp

// FUNCTION: 0x007268F0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Recipe *> >::GetMemberName(
    ECBase::ECDynArray<GUI::Recipe *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From
// src/Data/0x0072C600_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp

// FUNCTION: 0x0072B9B0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetMemberName(
    ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0072C600
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::GetMemberName(
    ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

void EmitAttributeShortGetText(SmartData::Attribute<short, SmartData::NoMemberLookup> *a)
{
    a->SmartData::Attribute<short, SmartData::NoMemberLookup>::GetText();
}
