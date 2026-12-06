#include "PCH/DataPCH.h"
#include "SmartData/TokenPath.h"
#include "SmartData/Attribute.h"
#include "SmartData/AttributeFormatters.h"

template <> inline __declspec(noinline) SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::~Attribute();

template <>
inline __declspec(noinline) SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Attribute(
    const SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> &) throw();

#include "AbilityGUIInfo.h"
#include "AbilityInstance.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCreatureAttribute.h"
#include "CClientExoApp.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Equipment.h"
#include "FilteredGroupedItemView.h"
#include "GUI/DragData.h"
#include "GUI/GUICommunityFeatures.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/GUIScreenshotInfo.h"
#include "GUI/HighlightInfo.h"
#include "GUI/TournamentScoreboardEntry.h"
#include "GUIISOEntry.h"
#include "ItemLocation.h"
#include "JournalEntry.h"
#include "LocString.h"
#include "Money.h"
#include "ObjectIDArrayIteratorImpl.h"
#include "PartyPickerEntry.h"
#include "PartyTactics.h"
#include "String/String.h"
#include "SmartData/ArrayMemberIteratorImpl.h"
#include "SmartData/ExternalStorage.h"
#include "SmartData/MapMemberIteratorImpl.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include "TlkString.h"
#include "Convert.h"
#include <intrin.h>
#include <new>
#include <string>
#include <string.h>
#include <vector>
#include <windows.h>

template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() const throw()
{
    return this->value;
}

template <>
__declspec(noinline) inline unsigned int SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::Get() const
    throw()
{
    return value;
}

template <>
__declspec(noinline) inline unsigned int SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::Get() const throw()
{
    return value;
}

extern ECBase::ECString g_emptyString;

void __cdecl ParseBoolFromWString(void *text, bool *out);

void __cdecl FormatBoolToWString(bool *value, void *out);

namespace SmartData
{
template <class T> void StringToValue(const ECBase::ECString &text, T *value);

template <class T> void ValueToString(T *value, ECBase::ECString *out);

void ConvertBoolFromString(void *string, unsigned char *out);

void ConvertBoolToString(const unsigned char *value, ECBase::ECString *outString);

typedef Attribute<ECBase::ECString> ECStringAttribute;

template <>
bool operator== <ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification>(const ECStringAttribute &a,
                                                                                          const ECStringAttribute &b);

template <> inline __declspec(noinline) short Attribute<short, NoMemberLookup>::Get() const throw()
{
    return this->value;
}

template <> inline __declspec(noinline) unsigned short Attribute<unsigned short, NoMemberLookup>::Get() const throw()
{
    return this->value;
}

template <> ECBase::ECString Attribute<short, NoMemberLookup>::GetText();

template <> ECBase::ECString Attribute<unsigned char, NoMemberLookup>::GetText();

template <> ECBase::ECString Attribute<AbilityInstance *, PointerMemberLookup>::GetText();

template <> ECBase::ECString Attribute<SmartObject *, PointerMemberLookup>::GetText();

template <> ECBase::ECString Attribute<GUI::DragData *, PointerMemberLookup>::GetText();

} // namespace SmartData
typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > AttributeMembers;

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage>
    ExternalStringAttribute;

typedef SmartData::Attribute<short> ShortAttribute;

typedef SmartData::Attribute<int> IntAttribute;

typedef ECBase::ECDynArray<IntAttribute> IntArray;

typedef SmartData::Attribute<bool> BoolAttribute;

typedef SmartData::Attribute<TlkString> TlkAttribute;

typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> CreatureAttribute;

typedef SmartData::Attribute<unsigned int, ObjectIDMemberLookup> ObjectIDAttribute;

typedef SmartData::Attribute<unsigned int> UnsignedAttribute;

typedef SmartData::Attribute<float> FloatAttribute;

typedef SmartData::Attribute<ECBase::ECDynArray<UnsignedAttribute>, SmartData::IndexedMemberLookup>
    UnsignedAttributeArray;

typedef SmartData::Attribute<ECBase::ECDynArray<FloatAttribute>, SmartData::IndexedMemberLookup> FloatAttributeArray;

template <> __forceinline ECBase::ECDynArray<UnsignedAttribute>::~ECDynArray()
{
}

template <> __forceinline ECBase::ECDynArray<FloatAttribute>::~ECDynArray()
{
}

typedef SmartData::Attribute<ECBase::ECDynArray<BoolAttribute>, SmartData::IndexedMemberLookup> BoolAttributeArray;

typedef SmartData::Attribute<ECBase::ECDynArray<ShortAttribute>, SmartData::IndexedMemberLookup> ShortAttributeArray;

typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> AbilityInstanceAttribute;

template <> bool ECBase::ECDynArray<IntAttribute>::operator!=(const ECDynArray &);

template <> bool ECBase::ECDynArray<BoolAttribute>::operator!=(const ECDynArray &);

template <> bool ECBase::ECDynArray<UnsignedAttribute>::operator!=(const ECDynArray &);

template <> bool ECBase::ECDynArray<FloatAttribute>::operator!=(const ECDynArray &);

template <> bool ECBase::ECDynArray<AbilityInstanceAttribute>::operator==(const ECDynArray &);

template <> bool ECBase::ECDynArray<ShortAttribute>::operator==(const ECDynArray &);

template <> bool ECBase::ECDynArray<SmartData::Attribute<TlkString> >::operator==(const ECDynArray &);

#include "Ability.h"
#include "Alert.h"
#include "ArmyInfo.h"
#include "Backpack.h"
#include "CCWayPoint.h"
#include "ChanterBoard.h"
#include "ChanterEntry.h"
#include "ClassRank.h"
#include "CodexEntry.h"
#include "CodexGroup.h"
#include "ConversationLine.h"
#include "ConversationRecord.h"
#include "EffectGUIInfo.h"
#include "HeroInfo.h"
#include "Inventory.h"
#include "ItemRepository.h"
#include "MapLocation.h"
#include "MapObject.h"
#include "MapTravelPoint.h"
#include "ModuleInfo.h"
#include "PartyMemberApproval.h"
#include "PartyTacticEntry.h"
#include "PlotGroup.h"
#include "PlotItems.h"
#include "PlotTip.h"
#include "PortraitProperties.h"
#include "PRCDownloadingContent.h"
#include "PRCInstalledContent.h"
#include "PRCOffer.h"
#include "Response.h"
#include "SaveFileInfo.h"
#include "Tutorial.h"
#include "GUI/AppearanceSlider.h"
#include "GUI/AppearanceSliderGroup.h"
#include "GUI/ChampionshipScoreboardEntry.h"
#include "GUI/GeneralScoreboardEntry.h"
#include "GUI/Ingredient.h"
#include "GUI/Recipe.h"

namespace GUI
{
void ResetDynArray(int, ECBase::ECDynArray<HighlightInfo *> *);

} // namespace GUI
__forceinline void *operator new(size_t size, ECBase::ECDynArray<GUI::HighlightInfo *> *view) throw()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> > Iterator;
    Iterator *result = (Iterator *)::operator new(size);
    if (result)
    {
        result->view = view;
    }
    return result;
}

__forceinline void *operator new(size_t size, ECBase::ECDynArray<GUIISOEntry *> *owner) throw()
{
    void *storage = ::operator new(size);
    if (storage)
        ((SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry *> > *)storage)->view = owner;
    return storage;
}

__forceinline void *operator new(unsigned int size, ECBase::ECDynArray<ClassRank *> *owner)
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank *> > Iterator;
    Iterator *result = (Iterator *)::operator new(size);
    if (result)
        result->view = owner;
    return result;
}

__forceinline void *operator new(size_t size, ECBase::ECDynArray<CCObject *> *view)
{
    void *storage = ::operator new(size);
    if (storage)
        static_cast<SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> > *>(storage)->view = view;
    return storage;
}

static __forceinline void *MakeIterator(void *view)
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> > *result =
        new ((ECBase::ECDynArray<GUI::HighlightInfo *> *)view)
            SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> >;
    if (result)
        result->index = 0;
    return result;
}

template <> ECBase::ECDynArray<FloatAttribute>::ECDynArray(const ECDynArray &other);

template <> ECBase::ECDynArray<UnsignedAttribute>::ECDynArray(const ECDynArray &other);

template <> double SmartData::Attribute<int, SmartData::NoMemberLookup>::GetNumber();

template <> SmartData::Attribute<int, SmartData::NoMemberLookup>::~Attribute();

template <> ECBase::ECString SmartData::Attribute<ECBase::ECString>::GetText();

template <> void *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::GetTextInto(void *out);

template <> void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> *SmartData::Attribute<
    ECBase::ECString, SmartData::NoMemberLookup>::Set(const ECBase::ECString &text);

template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::~Attribute();

template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::Attribute(ECBase::ECString const &value);

// FUNCTION: 0x00401D80 SmartData::IAttribute::~IAttribute

template <> void SmartData::Attribute<int, SmartData::NoMemberLookup>::SetFromText(void *text);

// FUNCTION: 0x004984E0
template <>
inline __declspec(noinline) SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00498650
template <>
inline __declspec(noinline) SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::Attribute(
    AbilityInstance *const &value) throw()
    : InternalStorage<AbilityInstance *>(value)
{
}

template <>
int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                         SmartData::ObserverNotification>::GetMemberCount();

template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::GetMemberName(unsigned int key);

template <>
unsigned int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *);

template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int);

template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::SetFromAttribute(void *other);

template <>
double SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                            SmartData::ObserverNotification>::GetNumber();

template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification> *
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::Set(
    float value);

template <>
float SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::Get() const throw();

template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                     SmartData::ObserverNotification>::~Attribute();

template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                     SmartData::ObserverNotification>::Attribute(const float &) throw();

template <> bool SmartData::Attribute<bool>::SetFromAttribute(void *other);

template <> double SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetNumber();

template <>
SmartData::Attribute<bool, SmartData::NoMemberLookup> *SmartData::Attribute<bool, SmartData::NoMemberLookup>::Set(
    bool value);

template <> SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::~Attribute();

template <>
SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::Attribute(unsigned char const &value) throw();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> const &value);

template <>
int SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,
                         SmartData::IndexedPointerMemberLookup>::GetMemberCount();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::Attribute(const Attribute &other);

template <> SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup>::Attribute(const Attribute &other) throw();

template <>
SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Attribute(const Attribute &other) throw();

template <> SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int id);

template <>
void *SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::FindMember(
    unsigned int key);

template <>
SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other) throw();

template <>
void *SmartData::IndexedPointerMemberLookup<FilteredGroupedItemView *>::GetMemberName(FilteredGroupedItemView *,
                                                                                      unsigned int index);

template <>
int SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::GetMemberCount();

template <>
bool SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::HasMember(
    unsigned int key);

template <> SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUI::Recipe *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUI::Ingredient *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Attribute(const Attribute &other);

template <> ObjectIDAttribute::Attribute(const Attribute &other) throw();

template <> void *CreatureAttribute::GetOwner();

template <> int SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberCount();

template <> unsigned int SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberId(void *name);

template <> SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup>::~Attribute();

template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::SetFromText(
    void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ArmyInfo *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::Attribute(const Attribute &other) throw();

template <>
SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::Attribute(const Attribute &other) throw();

template <> void SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::SetFromText(void *text);

template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ConversationRecord *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PlotTip *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CCObject *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CodexGroup *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PlotGroup *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<JournalEntry *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ConversationLine *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CodexEntry *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> > const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ChanterEntry *> const &value);

template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                         SmartData::IndexedMemberLookup>::GetMemberCount();

template <>
bool SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::HasMember(unsigned int key);

template <> void *SmartData::Attribute<SmartData::TlkArray, SmartData::IndexedMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key);

template <>
bool SmartData::operator==(const SmartData::Attribute<TlkString> &a, const SmartData::Attribute<TlkString> &b);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCObject *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup> &SmartData::Attribute<
    TlkString, SmartData::NoMemberLookup>::operator=(const Attribute &other);

template <> TlkAttribute::Attribute(const Attribute &other);

template <> SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::Attribute(ChanterBoard *const &value) throw();

template <> SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::Attribute(JournalEntry *const &value) throw();

template <> bool SmartData::Attribute<short, SmartData::NoMemberLookup>::SetFromAttribute(void *other);

template <> double SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::GetNumber();

template <> SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::~Attribute();

template <>
SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::Attribute(unsigned short const &value) throw();

template <>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<SaveFileInfo *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<HeroInfo *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> void *SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::GetTextInto(void *out);

template <> void ShortAttributeArray::SetFromText(void *text);

template <> ShortAttributeArray *ShortAttributeArray::Set(const ECBase::ECDynArray<ShortAttribute> &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> > const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<EffectGUIInfo *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ClassRank *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CCreatureAttribute *> const &value);

template <> void *SmartData::Attribute<SmartData::ShortArray, SmartData::IndexedMemberLookup>::CreateMemberIterator();

template <> void *ShortAttributeArray::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
bool SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>::HasMember(
    unsigned int key);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::AddMember(unsigned int key, void *value);

template <> SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup>::~Attribute();

template <> void *SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id);

template <> SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> void *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id);

template <> SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::SetMemberName(void *name,
                                                                                            unsigned int key);

template <>
void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::RemoveMember(unsigned int key);

template <> SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::FindMember(unsigned int token);

template <> SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup>::Attribute(PartyTactics *const &value) throw();

template <>
SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::Attribute(Inventory *const &value) throw();

template <> int SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::GetMemberCount();

template <>
SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::Attribute(Equipment *const &value) throw();

template <> bool IntAttribute::SetFromAttribute(void *other);

template <>
SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup>::Attribute(
    CCCreatureStats *const &value) throw();

template <> void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetOwner();

template <> int SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetMemberCount();

template <> bool AbilityInstanceAttribute::HasMember(unsigned int key);

template <>
SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup>::Attribute(
    PortraitProperties *const &value) throw();

template <> SmartData::Attribute<short, SmartData::NoMemberLookup>::Attribute(const Attribute &other) throw();

template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                     SmartData::ObserverNotification>::~Attribute();

template <> ECBase::ECString ExternalStringAttribute::GetText();

template <> void *ExternalStringAttribute::GetTextInto(void *out);

template <> ExternalStringAttribute *ExternalStringAttribute::Set(const ECBase::ECString &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<Tutorial *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<Response *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Attribute(const Attribute &other) throw();

template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CCCreature *> const &value);

template <> BoolAttributeArray *BoolAttributeArray::Set(const ECBase::ECDynArray<BoolAttribute> &value);

template <>
void SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PartyMemberApproval *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PartyPickerEntry *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::Attribute(
    ECBase::ECDynArray<unsigned int> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::FindMember(
    unsigned int token);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::FindMember(unsigned int token);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::~Attribute();

template <> void CreatureAttribute::AddMember(unsigned int id, void *member);

template <> SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::~Attribute();

template <> void *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::FindMember(unsigned int token);

template <> void *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::CreateMemberIterator();

template <> bool CreatureAttribute::HasMember(unsigned int key);

template <>
SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Attribute(CCCreature *const &value) throw();

template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup> *SmartData::
    Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup>::Set(
        const ECBase::ECDynArray<AbilityInstanceAttribute> &newArray);

template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<AbilityGUIInfo *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<AbilityInstance *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(
        ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > const &value);

template <> void *SmartData::Attribute<IntArray, SmartData::IndexedMemberLookup>::FindMember(unsigned int token);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                           SmartData::IndexedMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int index);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::Attribute(const Attribute &other) throw();

template <>
SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<Alert *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>::Attribute(
    const Attribute &other) throw();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                     SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>::Attribute(
    GUI::GUICommunityFeatures::GUIAchievementInfo *const &value) throw();

template <>
SmartData::Attribute<int, SmartData::NoMemberLookup> &SmartData::Attribute<int, SmartData::NoMemberLookup>::operator+=(
    int amount);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUIISOEntry *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUI::HighlightInfo *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> void *ObjectIDAttribute::GetOwner();

template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::CreateMemberIterator();

template <> int SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberCount();

template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberName(unsigned int key);

template <> unsigned int SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberId(void *name);

template <> void SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::SetMemberName(void *name, unsigned int key);

template <> void SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::RemoveMember(unsigned int key);

template <> void ObjectIDAttribute::AddMember(unsigned int id, void *member);

template <> bool ObjectIDAttribute::HasMember(unsigned int key);

template <> ObjectIDAttribute::~Attribute();

template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::FindMember(unsigned int token);

template <> SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::Attribute(const unsigned int &value) throw();

template <>
unsigned int SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetMemberId(void *name);

template <> SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::Attribute(GUI::DragData *const &value) throw();

template <> void *SmartData::Attribute<float, SmartData::NoMemberLookup>::GetTextInto(void *out);

template <> void SmartData::Attribute<float, SmartData::NoMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Attribute(const Attribute &other);

template <> SmartData::Attribute<float, SmartData::NoMemberLookup>::Attribute(const Attribute &other) throw();

template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text);

template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> > const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > const &value);

template <>
bool SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::HasMember(unsigned int index);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int index);

template <> void *SmartData::Attribute<SmartData::StringArray, SmartData::IndexedMemberLookup>::CreateMemberIterator();

template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                         SmartData::IndexedMemberLookup>::GetMemberCount();

template <>
bool SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::HasMember(unsigned int index);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int index);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup> *SmartData::Attribute<
    TlkString, SmartData::NoMemberLookup>::Set(const LocString &value);

template <> SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::~Attribute();

template <> void *SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::GetTextInto(void *out);

template <> void SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::SetFromText(void *text);

template <> TlkAttribute::Attribute(const LocString &value);

template <> SmartData::Attribute<float, SmartData::NoMemberLookup>::~Attribute();

template <> bool SmartData::Attribute<float, SmartData::NoMemberLookup>::SetFromAttribute(void *other);

template <> double SmartData::Attribute<float, SmartData::NoMemberLookup>::GetNumber();

template <>
SmartData::Attribute<float, SmartData::NoMemberLookup> *SmartData::Attribute<float, SmartData::NoMemberLookup>::Set(
    float value);

template <> SmartData::Attribute<float, SmartData::NoMemberLookup>::Attribute(float const &value) throw();

template <>
SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ModuleInfo *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<void *>, SmartData::IndexedPointerMemberLookup>::FindMember(
    unsigned int index);

template <> SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::~Attribute();

template <>
SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::Attribute(unsigned int const &value) throw();

template <> SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup>::Attribute(
    SmartData::SmartObject *const &value) throw();

template <>
ECBase::ECString *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage>::Get()
    const;

template <>
SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PRCOffer *> const &value);

// the exe folds this body with 0x00735AE0
template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    getter->Call();
    return 0;
}

// the exe folds this body with 0x00735AE0
template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    getter->Call();
    return 0;
}

template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                     SmartData::ObserverNotification>::Attribute(const ECBase::ECString &);

template <>
void *SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id);

template <> SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id);

template <> SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id);

template <> SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::FindMember(unsigned int index);

template <> SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::Attribute(Money *const &value) throw();

template <>
SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::Attribute(PlotItems *const &value) throw();

template <>
bool SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::HasMember(unsigned int index);

template <> void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::Attribute(Backpack *const &value) throw();

template <>
ECBase::ECString SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                      SmartData::ObserverNotification>::GetText();

template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::GetTextInto(void *out);

template <>
void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::SetFromText(void *text);

template <> void *SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetTextInto(void *out);

template <> void SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::AppearanceSlider<float> *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::AppearanceSliderGroup *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

// Folded with Attribute(const ECBase::ECString &) at 0x007510E0 by ICF.
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                 SmartData::ExternalStorage,
                                                 SmartData::ObserverNotification>::Attribute(const Attribute &)
{
}

template <>
SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<MapTravelPoint *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<MapLocation *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::SetMemberName(void *name, unsigned int key);

template <> void SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::RemoveMember(unsigned int key);

template <> void *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberName(unsigned int key);

template <> SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CCWayPoint *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <> void FloatAttributeArray::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value);

template <> FloatAttributeArray::Attribute(const T &value);

template <> FloatAttributeArray::Attribute(const Attribute &other);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PartyTacticEntry *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> void UnsignedAttributeArray::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value);

template <> UnsignedAttributeArray::Attribute(const T &value);

template <> UnsignedAttributeArray::Attribute(const Attribute &other);

template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                         SmartData::IndexedMemberLookup>::GetMemberCount();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetMemberName(unsigned int index);

template <> SmartData::Attribute<Ability *, SmartData::PointerMemberLookup>::~Attribute();

template <> void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::CreateMemberIterator();

template <>
SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other) throw();

template <> ECBase::ECString TlkAttribute::GetText();

// FUNCTION: 0x0053CC40
template <>
inline __declspec(noinline) ECBase::ECString *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                                   SmartData::ExternalStorage>::Get() const
{
    return value;
}

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup> *SmartData::
    Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::Set(
        const ECBase::ECDynArray<GUI::HighlightInfo *> &value);

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// The member table's slots the exe shares with other identical functions (0x004137C0, 0x007268D0, 0x0083A430,
// 0x0096BDF0, 0x006EF100).
typedef SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup> AttributeTable;

int AttributeTable::GetMemberCount()
{
    return (int)value.size();
}

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// The folded body at 0x005D8530 (annotated in src/App/CClientExoApp.cpp); this unit calls it for <void *>.

// FUNCTION: 0x005DDE30
template <>
inline __declspec(noinline) void *SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    LocString *loc = (LocString *)this->GetValueAddress();
    void *text = loc->GetText();
    ((ECBase::ECString *)out)->operator=(*(ECBase::ECString *)text);
    return out;
}

// FUNCTION: 0x0060C020
template <>
inline __declspec(noinline) SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::Attribute(
    GUI::DragData *const &value) throw()
    : InternalStorage<GUI::DragData *>(value)
{
}

// FUNCTION: 0x0060C060
template <>
inline __declspec(noinline) SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0060C0C0
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<AbilityInstance *,
                                                              SmartData::PointerMemberLookup>::GetMemberId(void *name)
{
    AbilityInstance *ability = Get();
    if (ability != 0)
    {
        return static_cast<SmartData::IAttribute &>(*ability).GetMemberId(name);
    }
    return 0;
}

// FUNCTION: 0x0060C110
template <>
inline __declspec(noinline) SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::Attribute(
    const unsigned int &value) throw()
    : InternalStorage<unsigned int>(value)
{
}

// FUNCTION: 0x0060C150
template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::FindMember(unsigned int token)
{
    CCObject *object = g_clientExoApp->GetObjectById(*GetValueAddress());
    if (object != 0)
    {
        return static_cast<SmartData::IAttribute &>(*object).CallVirtualSlot0(token);
    }
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x0060C180
template <> inline __declspec(noinline) ObjectIDAttribute::~Attribute()
{
}

// FUNCTION: 0x0060C1E0
template <> bool ObjectIDAttribute::HasMember(unsigned int key)
{
    unsigned int id = Get();
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
        return static_cast<IAttribute *>(object)->HasMember(key);
    return false;
}

// FUNCTION: 0x0060C210
template <> void ObjectIDAttribute::AddMember(unsigned int id, void *member)
{
    CCObject *object = g_clientExoApp->GetObjectById(*GetValueAddress());
    if (object != 0)
    {
        static_cast<SmartObject *>(object)->AddMember(id, static_cast<void *const volatile &>(member));
    }
    NotifyObservers();
}

// FUNCTION: 0x0060C250
template <> void SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::RemoveMember(unsigned int key)
{
    CCObject *object = g_clientExoApp->GetObjectById(*GetValueAddress());
    if (object != 0)
    {
        static_cast<SmartData::SmartObject *>(object)->RemoveMember(static_cast<const volatile unsigned int &>(key));
    }
    NotifyObservers();
}

// From src/Data/0x0060C290_SmartData_Attribute_SetMemberName.cpp
// FUNCTION: 0x0060C290
template <> void SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::SetMemberName(void *name, unsigned int key)
{
    unsigned int id = *GetValueAddress();
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object)
    {
        SmartData::SmartObject *members = object;
        members->SetMemberName(name, key);
    }
}

// FUNCTION: 0x0060C2C0
template <> unsigned int SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberId(void *name)
{
    CCObject *object = g_clientExoApp->GetObjectById(Get());
    if (object != 0)
    {
        SmartData::SmartObject *members = object;
        return members->GetMemberId(name);
    }
    return 0;
}

// FUNCTION: 0x0060C2F0
template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberName(unsigned int key)
{
    CCObject *object = g_clientExoApp->GetObjectById(Get());
    if (object != 0)
    {
        SmartData::SmartObject *members = object;
        return members->GetMemberName(key);
    }
    return &g_emptyString;
}

// FUNCTION: 0x0060C320
template <> int SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberCount()
{
    unsigned int id = this->value;
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
    {
        SmartData::SmartObject *members = object;
        return members->GetMemberCount();
    }
    return 0;
}

// FUNCTION: 0x0060C340
template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::CreateMemberIterator()
{
    unsigned int id = this->value;
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
    {
        return object->CreateMemberIterator();
    }
    return 0;
}

// FUNCTION: 0x0060C360
template <> void *ObjectIDAttribute::GetOwner()
{
    unsigned int id = value;
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
    {
        return static_cast<IAttribute *>(object)->GetOwner();
    }
    return 0;
}

// FUNCTION: 0x0060FC50
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0060FD50
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::HighlightInfo *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0060FD70
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    return MakeIterator((unsigned char *)this + 0xc);
}

// FUNCTION: 0x00610100
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::HighlightInfo *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::HighlightInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::HighlightInfo *> >(value)
{
}

// FUNCTION: 0x0061C110
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0061C210
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUIISOEntry *> >::GetMemberName(GetValueAddress(),
                                                                                                    key);
}

// FUNCTION: 0x0061C230
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry *> > *iterator =
        new ((ECBase::ECDynArray<GUIISOEntry *> *)((char *)this + 0xc))
            PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry *> >;
    if (iterator)
    {
        iterator->index = 0;
    }
    return iterator;
}

// FUNCTION: 0x0061C440
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUIISOEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUIISOEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUIISOEntry *> >(value)
{
}

// FUNCTION: 0x0061CB60
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUIISOEntry *> >(other.value)
{
}

// FUNCTION: 0x00621ED0
template <>
inline __declspec(noinline) SmartData::Attribute<int, SmartData::NoMemberLookup> &SmartData::Attribute<
    int, SmartData::NoMemberLookup>::operator+=(int amount)
{
    Set(Get() + amount);
    return *this;
}

// FUNCTION: 0x00621F20
template <>
inline __declspec(noinline) SmartData::Attribute<
    GUI::GUICommunityFeatures::GUIAchievementInfo *,
    SmartData::PointerMemberLookup>::Attribute(GUI::GUICommunityFeatures::GUIAchievementInfo *const &value) throw()
    : InternalStorage<GUI::GUICommunityFeatures::GUIAchievementInfo *>(value)
{
}

// FUNCTION: 0x00621F60
template <>
inline __declspec(noinline) SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *,
                                                 SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00624970
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00624A70
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int
                                                                                                            key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x00624A90
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> > *p =
        (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> > *)::operator new(12);
    if (p != 0)
    {
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >;
        p->view = (ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x00624B20
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00624C20
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
    SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<
        ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00624C40
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    void *p = ::operator new(0xc);
    if (p != 0)
    {
        ((SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> > *)
             p)
            ->view = (ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> *)((char *)this + 0xc);
        SmartData::PointerArrayMemberIteratorImpl<
            ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> > *iterator = new (p)
            SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// FUNCTION: 0x00624D00
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::GUIScreenshotInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >(value)
{
}

// FUNCTION: 0x00624D80
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                                 SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >(value)
{
}

// FUNCTION: 0x00624FD0
template <>
inline __declspec(noinline) SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *,
                                                 SmartData::PointerMemberLookup>::Attribute(const Attribute
                                                                                                &other) throw()
    : InternalStorage<GUI::GUICommunityFeatures::GUIAchievementInfo *>(other.value)
{
}

// FUNCTION: 0x00625000
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >(other.value)
{
}

// FUNCTION: 0x00625080
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >(other.value)
{
}

// FUNCTION: 0x006287C0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<Alert *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006288C0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Alert *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00628920
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<Alert *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> > *iterator =
        static_cast<SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> > *>(operator new(
            sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> >)));
    if (iterator)
    {
        iterator->view = &value;
        new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// FUNCTION: 0x00628A90
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<Alert *> const &value)
    : InternalStorage<ECBase::ECDynArray<Alert *> >(value)
{
}

// FUNCTION: 0x0062A120
template <>
inline __declspec(noinline) SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<AbilityInstance *>(other.value)
{
}

// FUNCTION: 0x0062B630
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0062B730
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityInstance *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0062B790
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance *> > *p =
        (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance *> > *)::operator new(0xc);
    if (p != 0)
    {
        p->view = (ECBase::ECDynArray<AbilityInstance *> *)((char *)this + 0xc);
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance *> >;
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x0062B7C0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0062B8C0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityGUIInfo *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0062B8E0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityGUIInfo *> > Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<AbilityGUIInfo *> *)((char *)this + 0x0c);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x0062B9E0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
    SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0062BA50 SmartData::operator==<AbilityInstance *,SmartData::PointerMemberLookup>
template bool SmartData::operator==(
    const SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                               SmartData::ObserverNotification> &,
    const SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                               SmartData::ObserverNotification> &);

// FUNCTION: 0x0062BB40
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberName(unsigned int index)
{
    return this->SmartData::IndexedMemberLookup<ECBase::ECDynArray<
        SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > >::GetMemberName(GetValueAddress(),
                                                                                                   index);
}

// FUNCTION: 0x0062BB60
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
    SmartData::IndexedMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::AbilityArray> Iterator;
    Iterator *iterator = (Iterator *)operator new(sizeof(Iterator));
    if (iterator)
    {
        iterator->container = (SmartData::AbilityArray *)((char *)this + 0xc);
        new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// FUNCTION: 0x0062BBC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<IntArray, SmartData::IndexedMemberLookup>::FindMember(
    unsigned int token)
{
    IntArray *array = GetValueAddress();
    if (array->InlineSize() > token)
    {
        return &(*array)[token];
    }
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x0062D060
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
    SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > >(
          value)
{
}

// FUNCTION: 0x0062D1A0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<AbilityInstance *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<AbilityInstance *> const &value)
    : InternalStorage<ECBase::ECDynArray<AbilityInstance *> >(value)
{
}

// FUNCTION: 0x0062D220
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<AbilityGUIInfo *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<AbilityGUIInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<AbilityGUIInfo *> >(value)
{
}

// FUNCTION: 0x0062D310
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>,
                                                 SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup>::Set(
    const ECBase::ECDynArray<AbilityInstanceAttribute> &newArray)
{
    if (this->value != newArray)
    {
        this->value = newArray;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x0062E3D0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
    SmartData::IndexedMemberLookup>::SetFromText(void *text)
{
    T local(*GetValueAddress());
    ArrayFromText(text, &local);
    Set(local);
}

// FUNCTION: 0x0062F590
template <>
inline __declspec(noinline) SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Attribute(
    CCCreature *const &value) throw()
    : InternalStorage<CCCreature *>(value)
{
}

// FUNCTION: 0x0062F5C0
template <> inline __declspec(noinline) bool CreatureAttribute::HasMember(unsigned int key)
{
    CCCreature *creature = Get();
    if (creature != 0)
    {
        return static_cast<IAttribute *>(creature)->HasMember(key);
    }
    return false;
}

// FUNCTION: 0x0062F5E0
template <>
inline __declspec(noinline) void *SmartData::Attribute<CCCreature *,
                                                       SmartData::PointerMemberLookup>::CreateMemberIterator()
{
    CCCreature *creature = this->value;
    if (creature != 0)
    {
        return static_cast<SmartData::SmartObject *>(creature)->CreateMemberIterator();
    }
    return 0;
}

// FUNCTION: 0x0062F740
template <>
inline __declspec(noinline) void *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::FindMember(
    unsigned int token)
{
    CCCreature **p = GetValueAddress();
    if (*p != 0)
    {
        return static_cast<SmartData::IAttribute *>(*p)->CallVirtualSlot0(token);
    }
    return &g_nullAttribute;
}

// FUNCTION: 0x0062F760
template <> inline __declspec(noinline) SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0062F7C0
template <> inline __declspec(noinline) void CreatureAttribute::AddMember(unsigned int id, void *member)
{
    CCCreature *creature = *GetValueAddress();
    if (creature != 0)
    {
        SmartObject *members = creature;
        members->AddMember(id, static_cast<void *const volatile &>(member));
    }
    NotifyObservers();
}

// FUNCTION: 0x00631910
template <>
inline
    __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00631A10
template <>
void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::GetMemberName(unsigned int key)
{
    return this->ObjectIDArrayMemberLookup<ECBase::ECDynArray<unsigned int> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00631A30
template <>
void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::CreateMemberIterator()
{
    void *mem = ::operator new(12);
    if (mem != 0)
    {
        return new (mem) ObjectIDArrayIteratorImpl((ECBase::ECDynArray<unsigned int> *)((char *)this + 0xc));
    }
    return 0;
}

// FUNCTION: 0x00631AB0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::FindMember(unsigned int token)
{
    ECBase::ECDynArray<unsigned int> *array = GetValueAddress();
    if (token < array->InlineSize())
    {
        CCObject *obj = g_clientExoApp->GetObjectById((*array)[token]);
        if (obj)
        {
            return (char *)obj + 0x34;
        }
    }
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x00631B30
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<CCCreature *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00631C30
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCCreature *> >::GetMemberName(GetValueAddress(),
                                                                                                   key);
}

// FUNCTION: 0x00631CC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::FindMember(unsigned int token)
{
    ECBase::ECDynArray<CCCreature *> *arr = GetValueAddress();
    if (token < arr->size())
    {
        CCCreature *&element = (*arr)[token];
        if (element != 0)
        {
            return (void *)((char *)element + 0x34);
        }
        return (void *)0;
    }
    return (void *)&SmartData::g_nullAttribute;
}

// FUNCTION: 0x006322E0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006323E0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x00632470
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00632570
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PartyMemberApproval *> >::GetMemberName(GetValueAddress(),
                                                                                                 key);
}

// FUNCTION: 0x00633450
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006334D0 SmartData::operator==<bool>
template bool SmartData::operator==(const SmartData::Attribute<bool> &, const SmartData::Attribute<bool> &);

// FUNCTION: 0x00633570
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key)
{
    return this->SmartData::IndexedMemberLookup<
        ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > >::GetMemberName(GetValueAddress(),
                                                                                                    key);
}

// FUNCTION: 0x00633590
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::BoolArray> Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->container = &value;
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x00635000
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::
    Attribute(ECBase::ECDynArray<unsigned int> const &value)
    : InternalStorage<ECBase::ECDynArray<unsigned int> >(value)
{
}

// FUNCTION: 0x00635080
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >, SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > >(value)
{
}

// FUNCTION: 0x006351C0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PartyPickerEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<PartyPickerEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<PartyPickerEntry *> >(value)
{
}

// FUNCTION: 0x00635240
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PartyMemberApproval *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<PartyMemberApproval *> const &value)
    : InternalStorage<ECBase::ECDynArray<PartyMemberApproval *> >(value)
{
}

// FUNCTION: 0x006354E0
template <>
void SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::SetFromText(void *text)
{
    ECBase::ECDynArray<unsigned int> local(*GetValueAddress());
    SmartData::ArrayFromText(text, &local);
    Set(local);
}

// FUNCTION: 0x00635560
template <>
inline __declspec(noinline) BoolAttributeArray *BoolAttributeArray::Set(const ECBase::ECDynArray<BoolAttribute> &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x006367D0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CCCreature *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<CCCreature *> const &value)
    : InternalStorage<ECBase::ECDynArray<CCCreature *> >(value)
{
}

// FUNCTION: 0x00636850
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::SetFromText(void *text)
{
    T local(*GetValueAddress());
    ArrayFromText(text, &local);
    Set(local);
}

// FUNCTION: 0x00689AD0
template <>
inline __declspec(noinline) SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<unsigned int>(other.value)
{
}

// FUNCTION: 0x00693720
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<Tutorial *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00693820
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Tutorial *> >::GetMemberName(GetValueAddress(),
                                                                                                 key);
}

// FUNCTION: 0x00693960
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<Tutorial *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<Tutorial *> const &value)
    : InternalStorage<ECBase::ECDynArray<Tutorial *> >(value)
{
}

// FUNCTION: 0x00693C90
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<Tutorial *> >(other.value)
{
}

// FUNCTION: 0x00696730
template <>
inline __declspec(noinline) ExternalStringAttribute *ExternalStringAttribute::Set(const ECBase::ECString &value)
{
    if (this->value->operator!=((ECBase::ECString *)&value))
    {
        *this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x00696800
template <> inline __declspec(noinline) void *ExternalStringAttribute::GetTextInto(void *out)
{
    *(ECBase::ECString *)out = *Get();
    return out;
}

// FUNCTION: 0x00696820
template <> inline __declspec(noinline) ECBase::ECString ExternalStringAttribute::GetText()
{
    ECBase::ECString result;
    result = *Get();
    return result;
}

// FUNCTION: 0x00696950
template <>
inline
    __declspec(noinline) SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                              SmartData::ObserverNotification>::~Attribute()
{
}

// FUNCTION: 0x0069FB40
template <>
inline __declspec(noinline) SmartData::Attribute<short, SmartData::NoMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<short>(other.value)
{
}

// FUNCTION: 0x006A4520
template <>
inline __declspec(noinline) SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup>::Attribute(
    PortraitProperties *const &value) throw()
    : InternalStorage<PortraitProperties *>(value)
{
}

// FUNCTION: 0x006A4550
template <> inline __declspec(noinline) bool AbilityInstanceAttribute::HasMember(unsigned int key)
{
    AbilityInstance *ability = Get();
    if (ability != 0)
        return static_cast<IAttribute *>(ability)->HasMember(key);
    return false;
}

// FUNCTION: 0x006A4570
template <>
inline __declspec(noinline) int SmartData::Attribute<AbilityInstance *,
                                                     SmartData::PointerMemberLookup>::GetMemberCount()
{
    AbilityInstance *p = this->value;
    if (p != 0)
        return p->GetMemberCount();
    return 0;
}

// FUNCTION: 0x006A4590
template <>
inline __declspec(noinline) void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetOwner()
{
    AbilityInstance *o = this->value;
    if (o != 0)
    {
        return o->GetOwner();
    }
    return 0;
}

// FUNCTION: 0x006A45C0
template <>
inline __declspec(noinline) SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup>::Attribute(
    CCCreatureStats *const &value) throw()
    : InternalStorage<CCCreatureStats *>(value)
{
}

// FUNCTION: 0x006A45F0
template <> inline __declspec(noinline) bool IntAttribute::SetFromAttribute(void *other)
{
    IntAttribute *o = (IntAttribute *)other;
    int *a = o->GetTypeTag();
    int *b = this->GetTypeTag();
    if (b == a)
    {
        Set(o->Get());
        return true;
    }
    return false;
}

// FUNCTION: 0x006A4650
template <>
inline __declspec(noinline) SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::Attribute(
    Equipment *const &value) throw()
    : InternalStorage<Equipment *>(value)
{
}

// FUNCTION: 0x006A4680
template <>
inline __declspec(noinline) int SmartData::Attribute<Equipment *,
                                                     SmartData::IndexedPointerMemberLookup>::GetMemberCount()
{
    ItemLocation *location = value;
    if (location != 0)
    {
        return location->CountItems();
    }
    return 0;
}

// FUNCTION: 0x006A4720
template <>
inline __declspec(noinline) SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::Attribute(
    Inventory *const &value) throw()
    : InternalStorage<Inventory *>(value)
{
}

// FUNCTION: 0x006A47F0
template <>
inline __declspec(noinline) SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup>::Attribute(
    PartyTactics *const &value) throw()
    : InternalStorage<PartyTactics *>(value)
{
}

// FUNCTION: 0x006A48D0
template <>
inline __declspec(noinline) SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4990
template <>
inline __declspec(noinline) void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::FindMember(
    unsigned int token)
{
    AbilityInstance **p = GetValueAddress();
    if (*p != 0)
    {
        return static_cast<SmartData::IAttribute *>(*p)->CallVirtualSlot0(token);
    }
    return &g_nullAttribute;
}

// FUNCTION: 0x006A49B0
template <>
inline __declspec(noinline) SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4A10
template <>
inline __declspec(noinline) void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::RemoveMember(
    unsigned int key)
{
    AbilityInstance **p = GetValueAddress();
    if (*p != 0)
    {
        (*p)->RemoveMember(key);
    }
    this->NotifyObservers();
}

// FUNCTION: 0x006A4A40
template <>
inline __declspec(noinline) void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::SetMemberName(
    void *name, unsigned int key)
{
    AbilityInstance **p = GetValueAddress();
    if (*p != 0)
    {
        (*p)->SetMemberName(name, key);
    }
}

// FUNCTION: 0x006A4A60
template <>
inline __declspec(noinline) SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4AC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    Equipment *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<Equipment *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x006A4AE0
template <>
inline __declspec(noinline) void *SmartData::Attribute<Equipment *,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    Equipment *v = this->value;
    if (v != 0)
    {
        void *p = ::operator new(0xc);
        if (p != 0)
        {
            PointerArrayMemberIteratorImpl<Equipment> *it = (PointerArrayMemberIteratorImpl<Equipment> *)p;
            new (it) PointerArrayMemberIteratorImpl<Equipment>;
            it->view = v;
            it->index = 0;
            return it;
        }
    }
    return 0;
}

// FUNCTION: 0x006A4B10
template <>
inline __declspec(noinline) SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4B70
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    Inventory *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<Inventory *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x006A4B90
template <>
inline __declspec(noinline) void *SmartData::Attribute<Inventory *,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    Inventory *owner = value;
    if (owner != 0)
    {
        SmartData::PointerArrayMemberIteratorImpl<Inventory> *result =
            static_cast<SmartData::PointerArrayMemberIteratorImpl<Inventory> *>(
                ::operator new(sizeof(SmartData::PointerArrayMemberIteratorImpl<Inventory>)));
        if (result != 0)
        {
            result->view = owner;
            new (result) SmartData::PointerArrayMemberIteratorImpl<Inventory>;
            result->index = 0;
            return result;
        }
        return 0;
    }
    return 0;
}

// FUNCTION: 0x006A4BC0
template <>
inline __declspec(noinline) SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4C20
template <>
inline __declspec(noinline) void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::AddMember(
    unsigned int key, void *value)
{
    AbilityInstance **p = GetValueAddress();
    if (*p != 0)
    {
        (*p)->AddMember(key, value);
    }
    this->NotifyObservers();
}

// FUNCTION: 0x006AED50
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006AEE50
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x006AEE70
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCreatureAttribute *> > Iterator;
    Iterator *p = (Iterator *)::operator new(sizeof(Iterator));
    if (p)
    {
        p->view = (ECBase::ECDynArray<CCreatureAttribute *> *)((char *)this + 0xc);
        new (p) Iterator;
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006AEEE0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006AEFE0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank *> >::GetMemberName(GetValueAddress(),
                                                                                                  key);
}

// FUNCTION: 0x006AF000
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank *> > Iterator;
    Iterator *result = new ((ECBase::ECDynArray<ClassRank *> *)((char *)this + 0xc)) Iterator;
    if (result)
        result->index = 0;
    return result;
}

// FUNCTION: 0x006AF070
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>::HasMember(unsigned int key)
{
    T *array = GetValueAddress();
    T::value_type *first = array->RawFirst();
    const unsigned int count = first == 0 ? 0 : static_cast<unsigned int>(array->RawLast() - first);
    return key < count;
}

// FUNCTION: 0x006AF0A0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006AF1A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo *> >::GetMemberName(GetValueAddress(),
                                                                                                      key);
}

// FUNCTION: 0x006AF1C0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    void *p = ::operator new(0xc);
    if (p != 0)
    {
        SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo *> > *iterator =
            (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo *> > *)p;
        iterator->view = (ECBase::ECDynArray<EffectGUIInfo *> *)((char *)this + 0xc);
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo *> >;
        iterator->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006AFFE0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006B00E0
template <> inline __declspec(noinline) void *ShortAttributeArray::GetMemberName(unsigned int key)
{
    return SmartData::IndexedMemberLookup<ECBase::ECDynArray<ShortAttribute> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006B0100
template <>
inline __declspec(noinline) void *SmartData::Attribute<SmartData::ShortArray,
                                                       SmartData::IndexedMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::ShortArray> Iterator;
    Iterator *iterator = (Iterator *)::operator new(sizeof(Iterator));
    if (iterator != 0)
    {
        iterator->Iterator::ArrayMemberIteratorImpl();
        iterator->container = (SmartData::ShortArray *)((char *)this + 0xc);
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// FUNCTION: 0x006B3C80
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CCreatureAttribute *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<CCreatureAttribute *> const &value)
    : InternalStorage<ECBase::ECDynArray<CCreatureAttribute *> >(value)
{
}

// FUNCTION: 0x006B3D00
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ClassRank *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<ClassRank *> const &value)
    : InternalStorage<ECBase::ECDynArray<ClassRank *> >(value)
{
}

// FUNCTION: 0x006B3D80
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<EffectGUIInfo *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<EffectGUIInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<EffectGUIInfo *> >(value)
{
}

// FUNCTION: 0x006B3E00
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >, SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> > >(value)
{
}

// FUNCTION: 0x006B3F80
template <>
inline __declspec(noinline) ShortAttributeArray *ShortAttributeArray::Set(
    const ECBase::ECDynArray<ShortAttribute> &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x006B9D40
template <> inline __declspec(noinline) void ShortAttributeArray::SetFromText(void *text)
{
    ECBase::ECDynArray<ShortAttribute> tmp(*GetValueAddress());
    SmartData::ArrayFromText(text, &tmp);
    Set(tmp);
}

// FUNCTION: 0x006BFAE0
template <>
inline __declspec(noinline) void *SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::GetTextInto(
    void *out)
{
    ECBase::ECString::AssignInt((int)Get(), (ECBase::ECString *)out);
    return out;
}

// FUNCTION: 0x006EAFE0
template <>
inline __declspec(noinline) SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::Attribute(
    unsigned short const &value) throw()
    : InternalStorage<unsigned short>(value)
{
}

// FUNCTION: 0x006EB030
template <> inline __declspec(noinline) SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EB090
template <>
inline __declspec(noinline) double SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::GetNumber()
{
    return (double)Get();
}

// FUNCTION: 0x006EB0B0
template <>
inline __declspec(noinline) bool SmartData::Attribute<short, SmartData::NoMemberLookup>::SetFromAttribute(void *other)
{
    Attribute *source = (Attribute *)other;
    int *a = source->GetTypeTag();
    int *b = this->GetTypeTag();
    if (b == a)
    {
        Set(source->Get());
        return true;
    }
    return false;
}

// FUNCTION: 0x006EB100
template <>
inline __declspec(noinline) SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::Attribute(
    JournalEntry *const &value) throw()
    : InternalStorage<JournalEntry *>(value)
{
}

// FUNCTION: 0x006EB140
template <>
inline __declspec(noinline) SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EB1A0
template <>
inline __declspec(noinline) SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::Attribute(
    ChanterBoard *const &value) throw()
    : InternalStorage<ChanterBoard *>(value)
{
}

// FUNCTION: 0x006EB1D0 SmartData::Attribute<ChanterBoard *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::NotifyObservers

// FUNCTION: 0x006EB1F0
template <>
inline __declspec(noinline) SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EB390
template <>
inline __declspec(noinline) TlkAttribute::Attribute(const Attribute &other) : InternalStorage<TlkString>(other.value)
{
}

// FUNCTION: 0x006ED4B0
template <>
inline __declspec(noinline) SmartData::Attribute<TlkString, SmartData::NoMemberLookup> &SmartData::Attribute<
    TlkString, SmartData::NoMemberLookup>::operator=(const Attribute &other)
{
    const TlkString *value = &other ? &other.value : 0;
    value->CopyTo(&this->value);
    const ObserverNotification *notification = &other ? &other : 0;
    observers = notification->observers;
    return *this;
}

// FUNCTION: 0x006EEB80
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EEC80
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<JournalEntry *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EECA0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<JournalEntry *> > Impl;
    Impl *p = (Impl *)::operator new(0xc);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<JournalEntry *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006EED10
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EEE10
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PlotGroup *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EEE30
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup *> > Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PlotGroup *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006EEEA0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EEFA0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<CodexGroup *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EEFC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexGroup *> > Impl;
    Impl *p = (Impl *)::operator new(sizeof(Impl));
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<CodexGroup *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006EF090
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EF1A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationRecord *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EF1C0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationRecord *> > Impl;
    Impl *p = (Impl *)::operator new(0xc);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ConversationRecord *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006EF6F0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EF7F0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ChanterEntry *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EF810
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ChanterEntry *> > Impl;
    Impl *p = (Impl *)::operator new(0xc);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ChanterEntry *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006EF880
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EF980
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<CodexEntry *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EF9A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexEntry *> > Iterator;
    Iterator *result = (Iterator *)::operator new(sizeof(Iterator));
    if (result)
    {
        result->view = (ECBase::ECDynArray<CodexEntry *> *)((char *)this + 0xc);
        Iterator *constructed = new (result) Iterator;
        constructed->index = 0;
        return constructed;
    }
    return 0;
}

// FUNCTION: 0x006EFA10
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EFB10
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationLine *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EFB30
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationLine *> > Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ConversationLine *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006EFBA0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<CCObject *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EFCA0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<CCObject *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EFCC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<CCObject *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> > *p =
        new ((ECBase::ECDynArray<CCObject *> *)((char *)this + 0xc))
            SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> >;
    if (p)
        p->index = 0;
    return p;
}

// FUNCTION: 0x006EFD30
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EFE30
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PlotTip *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EFE50
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotTip *> > Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PlotTip *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006F0BD0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006F0C40
template <>
inline __declspec(noinline) bool SmartData::operator==(const SmartData::Attribute<TlkString> &a,
                                                       const SmartData::Attribute<TlkString> &b)
{
    return const_cast<TlkString &>(a.Get()) == const_cast<TlkString &>(b.Get());
}

// FUNCTION: 0x006F0D30
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> > >::
        GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006F0D50
template <>
inline __declspec(noinline) void *SmartData::Attribute<SmartData::TlkArray,
                                                       SmartData::IndexedMemberLookup>::CreateMemberIterator()
{
    void *p = ::operator new(12);
    if (p != 0)
    {
        ((ArrayMemberIteratorImpl<TlkArray> *)p)->container = (TlkArray *)((char *)this + 0x0c);
        ArrayMemberIteratorImpl<TlkArray> *iterator = new (p) ArrayMemberIteratorImpl<TlkArray>;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// FUNCTION: 0x006F0E10
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::HasMember(unsigned int key)
{
    T *array = GetValueAddress();
    T::value_type *first = array->RawFirst();
    const unsigned int count = first == 0 ? 0 : static_cast<unsigned int>(array->RawLast() - first);
    return key < count;
}

// FUNCTION: 0x006F0E50
template <>
inline __declspec(noinline) int SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberCount()
{
    T::value_type *first = value.RawFirst();
    if (first == 0)
    {
        return 0;
    }
    return static_cast<int>(value.RawLast() - first);
}

// FUNCTION: 0x006F15E0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ChanterEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<ChanterEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<ChanterEntry *> >(value)
{
}

// FUNCTION: 0x006F16D0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >, SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> > >(value)
{
}

// FUNCTION: 0x006F1750
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >, SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x006F1790
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CodexEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<CodexEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<CodexEntry *> >(value)
{
}

// FUNCTION: 0x006F1810
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ConversationLine *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<ConversationLine *> const &value)
    : InternalStorage<ECBase::ECDynArray<ConversationLine *> >(value)
{
}

// FUNCTION: 0x006F1890
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<JournalEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<JournalEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<JournalEntry *> >(value)
{
}

// FUNCTION: 0x006F1910
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PlotGroup *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<PlotGroup *> const &value)
    : InternalStorage<ECBase::ECDynArray<PlotGroup *> >(value)
{
}

// FUNCTION: 0x006F1990
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CodexGroup *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<CodexGroup *> const &value)
    : InternalStorage<ECBase::ECDynArray<CodexGroup *> >(value)
{
}

// FUNCTION: 0x006F1A10
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CCObject *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<CCObject *> const &value)
    : InternalStorage<ECBase::ECDynArray<CCObject *> >(value)
{
}

// FUNCTION: 0x006F1A90
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<PlotTip *> const &value)
    : InternalStorage<ECBase::ECDynArray<PlotTip *> >(value)
{
}

// FUNCTION: 0x006F1B10
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ConversationRecord *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<ConversationRecord *> const &value)
    : InternalStorage<ECBase::ECDynArray<ConversationRecord *> >(value)
{
}

// FUNCTION: 0x006F39D0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::SetFromText(void *text)
{
    T local(*GetValueAddress());
    ArrayFromText(text, &local);
    Set(local);
}

// FUNCTION: 0x006F5C20
template <>
inline __declspec(noinline) void SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::SetFromText(
    void *text)
{
    unsigned short value = Get();
    Convert::StringToUint16(*static_cast<const ECBase::ECString *>(text), &value);
    Set(value);
}

// FUNCTION: 0x006F6B40
template <>
inline __declspec(noinline) SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<JournalEntry *>(other.value)
{
}

// FUNCTION: 0x006F6B70
template <>
inline __declspec(noinline) SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<ChanterBoard *>(other.value)
{
}

// FUNCTION: 0x006F6BA0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<JournalEntry *> >(other.value)
{
}

// FUNCTION: 0x006F6C20
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<PlotGroup *> >(other.value)
{
}

// FUNCTION: 0x006F6CA0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<CodexGroup *> >(other.value)
{
}

// FUNCTION: 0x006F6D20
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<CCObject *> >(other.value)
{
}

// FUNCTION: 0x006F6DA0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<PlotTip *> >(other.value)
{
}

// FUNCTION: 0x006F6E20
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<ConversationRecord *> >(other.value)
{
}

// FUNCTION: 0x006FD350
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006FD490
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ArmyInfo *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006FD500
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ArmyInfo *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<ArmyInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<ArmyInfo *> >(value)
{
}

// FUNCTION: 0x006FD8E0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<ArmyInfo *> >(other.value)
{
}

// FUNCTION: 0x006FDEE0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                                                      SmartData::IndexedPointerMemberLookup>::SetFromText(void *text)
{
    T local(*GetValueAddress());
    GUI::ResetDynArray((int)text, &local);
    Set(local);
}

// FUNCTION: 0x00700530
template <> inline __declspec(noinline) SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00700590
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<CCCreature *,
                                                              SmartData::PointerMemberLookup>::GetMemberId(void *name)
{
    CCCreature *creature = Get();
    if (creature != 0)
    {
        return static_cast<SmartData::SmartObject *>(creature)->GetMemberId(name);
    }
    return 0;
}

// FUNCTION: 0x007005B0
template <>
inline __declspec(noinline) int SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberCount()
{
    if (value != 0)
    {
        return static_cast<SmartData::SmartObject *>(value)->GetMemberCount();
    }
    return 0;
}

// FUNCTION: 0x007005D0
template <> inline __declspec(noinline) void *CreatureAttribute::GetOwner()
{
    CCCreature *creature = value;
    if (creature != 0)
    {
        return static_cast<SmartObject *>(creature)->GetOwner();
    }
    return 0;
}

// FUNCTION: 0x007218C0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > >(other.value)
{
}

// FUNCTION: 0x00726680
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00726780
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Ingredient *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00726840
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00726970
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Recipe *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00726A40
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::Ingredient *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::Ingredient *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::Ingredient *> >(value)
{
}

// From src/Data/0x00726AC0_SmartData_Attribute_Set.cpp
// FUNCTION: 0x00726AC0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                                                 SmartData::IndexedPointerMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::Set(
    const ECBase::ECDynArray<GUI::HighlightInfo *> &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x00726B00
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::Recipe *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::Recipe *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::Recipe *> >(value)
{
}

// FUNCTION: 0x007275C0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUI::Recipe *> >(other.value)
{
}

// FUNCTION: 0x00729440
template <>
inline __declspec(noinline) SmartData::Attribute<FilteredGroupedItemView *,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007294A0
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::HasMember(unsigned int key)
{
    FilteredGroupedItemView *view = Get();
    const int found = view != 0 ? static_cast<int>(key < static_cast<unsigned int>(view->GetEntryCount())) : 0;
    bool result;
    memcpy(&result, &found, sizeof(result));
    return result;
}

// FUNCTION: 0x007294C0
template <>
inline __declspec(noinline) int SmartData::Attribute<FilteredGroupedItemView *,
                                                     SmartData::IndexedPointerMemberLookup>::GetMemberCount()
{
    if (value != 0)
    {
        return value->GetEntryCount();
    }
    return 0;
}

// FUNCTION: 0x007294F0
template <>
void *SmartData::IndexedPointerMemberLookup<FilteredGroupedItemView *>::GetMemberName(FilteredGroupedItemView *,
                                                                                      unsigned int index)
{
    static ECBase::ECString s_buffer;
    s_buffer.IntToWide(index);
    return &s_buffer;
}

// FUNCTION: 0x00729680
template <>
inline __declspec(noinline) SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other) throw()
    : InternalStorage<FilteredGroupedItemView *>(other.value)
{
}

// FUNCTION: 0x00729AC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::FindMember(unsigned int key)
{
    FilteredGroupedItemView *view = *GetValueAddress();
    if (view != 0)
    {
        if (key < (unsigned int)view->GetEntryCount())
        {
            return view->GetEntry(key);
        }
    }
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x00729AF0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<FilteredGroupedItemView *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x0072B930
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0072BA30
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
    SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0072BA50
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> > Impl;
    Impl *it = (Impl *)::operator new(12);
    if (it != 0)
    {
        it->view = (ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> *)((char *)this + 0xc);
        new (it) Impl;
        it->index = 0;
        return it;
    }
    return 0;
}

// FUNCTION: 0x0072BA80
template <>
inline __declspec(noinline) int SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,
                                                     SmartData::IndexedPointerMemberLookup>::GetMemberCount()
{
    T::value_type *first = value.RawFirst();
    if (first == 0)
    {
        return 0;
    }
    return static_cast<int>(value.RawLast() - first);
}

// FUNCTION: 0x0072BC50
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >(value)
{
}

// FUNCTION: 0x0072BFF0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >(other.value)
{
}

// FUNCTION: 0x0072C580
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0072C680
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
    SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0072C6A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> > Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        p->Impl::PointerArrayMemberIteratorImpl();
        p->view = (ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x0072C810
template <>
inline __declspec(noinline) SmartData::
    Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
        ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >(value)
{
}

// FUNCTION: 0x0072CBB0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >(other.value)
{
}

// FUNCTION: 0x0072D210
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0072D310
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
    SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0072D330
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> Array;
    typedef PointerArrayMemberIteratorImpl<Array> Iter;
    Iter *it = (Iter *)::operator new(0xc);
    if (it != 0)
    {
        it->view = (Array *)((char *)this + 0xc);
        _ReadWriteBarrier();
        it->PointerArrayMemberIteratorImpl<Array>::PointerArrayMemberIteratorImpl();
        it->index = 0;
        return it;
    }
    return 0;
}

// FUNCTION: 0x0072D3C0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >(value)
{
}

// FUNCTION: 0x0072D6B0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >(other.value)
{
}

// FUNCTION: 0x00735820
template <>
inline __declspec(noinline) SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::Attribute(
    unsigned char const &value) throw()
    : InternalStorage<unsigned char>(value)
{
}

// FUNCTION: 0x00735860
template <> inline __declspec(noinline) SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007358C0
template <>
inline __declspec(noinline) SmartData::Attribute<bool, SmartData::NoMemberLookup> *SmartData::Attribute<
    bool, SmartData::NoMemberLookup>::Set(bool value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x007358E0
template <>
inline __declspec(noinline) double SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetNumber()
{
    return (double)Get();
}

// FUNCTION: 0x00735900
template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::SetFromAttribute(void *other)
{
    Attribute *attribute = static_cast<Attribute *>(other);
    int *type = attribute->GetTypeTag();
    if (GetTypeTag() == type)
    {
        Set(attribute->Get());
        return true;
    }
    return false;
}

// FUNCTION: 0x00735950
template <>
inline __declspec(noinline) SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                                 SmartData::ObserverNotification>::Attribute(const float &) throw()
{
}

// FUNCTION: 0x00735990
template <>
inline __declspec(noinline) SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                                 SmartData::ObserverNotification>::~Attribute()
{
}

// FUNCTION: 0x007359F0
template <>
float SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::Get() const throw()
{
    return getter->Call();
}

// FUNCTION: 0x00735A00
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification> *
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::Set(
    float value)
{
    if (getter->Call() != value)
    {
        setter->Call(value);
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x00735A50
template <>
double SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                            SmartData::ObserverNotification>::GetNumber()
{
    return Get();
}

// FUNCTION: 0x00735A60
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::SetFromAttribute(void *other)
{
    Attribute *attribute = static_cast<Attribute *>(other);
    int *type = attribute->GetTypeTag();
    if (GetTypeTag() == type)
    {
        Set(attribute->Get());
        return true;
    }
    return false;
}

// FUNCTION: 0x00735AB0
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    Get();
    return false;
}

// FUNCTION: 0x00735AC0
template <>
unsigned int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    Get();
    return 0;
}

// FUNCTION: 0x00735AD0
template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    Get();
    return &g_emptyString;
}

// FUNCTION: 0x00735AE0
template <>
int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    getter->Call();
    return 0;
}

// FUNCTION: 0x00738C10
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00738D20
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::AppearanceSliderGroup *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int
                                                                                                                key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x00738D40
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> > Impl;
    Impl *p = (Impl *)operator new(sizeof(Impl));
    if (p != 0)
    {
        p->view = (ECBase::ECDynArray<GUI::AppearanceSliderGroup *> *)((char *)this + 0xc);
        new (p) Impl;
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x00738EA0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00738FA0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
    SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x00738FC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> > Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<GUI::AppearanceSlider<float> *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x007395C0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::AppearanceSliderGroup *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >(value)
{
}

// FUNCTION: 0x00739640
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::AppearanceSlider<float> *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >(value)
{
}

// FUNCTION: 0x007398D0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >(other.value)
{
}

// FUNCTION: 0x00739950
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >(other.value)
{
}

// FUNCTION: 0x0073B200
template <>
inline __declspec(noinline) void SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    int v;
    *(unsigned char *)&v = Get();
    SmartData::ConvertBoolFromString(text, (unsigned char *)&v);
    this->Set(v);
}

// FUNCTION: 0x0073B240
template <>
inline __declspec(noinline) void *SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    unsigned char b = Get();
    SmartData::ConvertBoolToString(&b, (ECBase::ECString *)out);
    return out;
}

// FUNCTION: 0x0073B300
template <>
void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::SetFromText(void *text)
{
    float value = Get();
    String::ToFloat(*static_cast<const ECBase::ECString *>(text), &value);
    Set(value);
}

// FUNCTION: 0x0073B340
template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::GetTextInto(void *out)
{
    float v = Get();
    String::FromFloat(&v, static_cast<ECBase::ECString *>(out));
    return out;
}

// From src/Data/0x0073B370_SmartData_Attribute_GetText.cpp
// FUNCTION: 0x0073B370
template <>
ECBase::ECString SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                      SmartData::ObserverNotification>::GetText()
{
    char buffer[8];
    *buffer = 0;
    ECBase::ECString text;
    float value = Get();
    String::FromFloat(&value, &text);
    return text;
}

// FUNCTION: 0x0073F7F0
template <>
inline __declspec(noinline) SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::Attribute(
    Backpack *const &value) throw()
    : InternalStorage<Backpack *>(value)
{
}

// FUNCTION: 0x0073F820
template <>
inline __declspec(noinline) void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::SetFromText(
    void *text)
{
    Set(Get());
}

// FUNCTION: 0x0073F840
template <>
inline __declspec(noinline) bool SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::HasMember(
    unsigned int index)
{
    ItemLocation *location = Get();
    const int found = location != 0 ? static_cast<int>(index < static_cast<unsigned int>(location->CountItems())) : 0;
    bool result;
    memcpy(&result, &found, sizeof(result));
    return result;
}

// FUNCTION: 0x0073F920
template <>
inline __declspec(noinline) SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::Attribute(
    PlotItems *const &value) throw()
    : InternalStorage<PlotItems *>(value)
{
}

// FUNCTION: 0x0073F9E0
template <>
inline __declspec(noinline) SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::Attribute(
    Money *const &value) throw()
    : InternalStorage<Money *>(value)
{
}

// FUNCTION: 0x0073FA20
template <>
inline __declspec(noinline) void *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::FindMember(
    unsigned int index)
{
    ItemLocation *loc = *GetValueAddress();
    if (loc != 0)
    {
        unsigned int count = (unsigned int)loc->CountItems();
        if (index < count)
        {
            return loc->GetItemAttributeByIndex(index);
        }
    }
    return &g_nullAttribute;
}

// FUNCTION: 0x0073FA50
template <>
inline __declspec(noinline) SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0073FAB0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    Backpack *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<Backpack *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x0073FAD0
template <>
inline __declspec(noinline) SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0073FB30
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    PlotItems *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<PlotItems *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x0073FB50
template <> inline __declspec(noinline) SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0074D4B0
template <>
inline __declspec(noinline) SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0074D510
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ItemRepository *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<ItemRepository *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x007510E0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                 SmartData::ExternalStorage,
                                                 SmartData::ObserverNotification>::Attribute(const ECBase::ECString &)
{
}

// FUNCTION: 0x00751110
template <>
inline __declspec(noinline) SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<ItemRepository *>(other.value)
{
}

// FUNCTION: 0x00759FE0
template <>
inline __declspec(noinline) void *SmartData::Attribute<AbilityInstance *,
                                                       SmartData::PointerMemberLookup>::CreateMemberIterator()
{
    if (value != 0)
    {
        return static_cast<SmartData::IAttribute *>(value)->CreateMemberIterator();
    }
    return 0;
}

// FUNCTION: 0x0075A040
template <> inline __declspec(noinline) SmartData::Attribute<Ability *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0075A0A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    AbilityInstance *, SmartData::PointerMemberLookup>::GetMemberName(unsigned int index)
{
    AbilityInstance *p = Get();
    if (p != 0)
    {
        return static_cast<SmartData::IAttribute *>(p)->GetMemberName(index);
    }
    return &g_emptyString;
}

// FUNCTION: 0x0076A250
template <>
inline __declspec(noinline) int SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberCount()
{
    T::value_type *first = value.RawFirst();
    if (first == 0)
    {
        return 0;
    }
    return static_cast<int>(value.RawLast() - first);
}

// FUNCTION: 0x0076A870
template <> inline __declspec(noinline) ECBase::ECDynArray<UnsignedAttribute>::ECDynArray(const ECDynArray &other)
{
    ECDynArrayCopyAssign(*this, other);
}

// FUNCTION: 0x0076B6F0
template <>
inline __declspec(noinline) UnsignedAttributeArray::Attribute(const Attribute &other) : InternalStorage<T>(other.value)
{
}

// FUNCTION: 0x0076B770
template <> inline __declspec(noinline) UnsignedAttributeArray::Attribute(const T &value) : InternalStorage<T>(value)
{
}

// FUNCTION: 0x0076C620
template <> inline __declspec(noinline) void UnsignedAttributeArray::SetFromText(void *text)
{
    T values(*GetValueAddress());
    ArrayFromText(text, &values);
    Set(values);
}

// FUNCTION: 0x007B5170
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007B5280
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
    SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x007B6690
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007B67D0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedMemberLookup<
        ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> > >::GetMemberName(GetValueAddress(),
                                                                                                     key);
}

// FUNCTION: 0x007B6EC0
template <> inline __declspec(noinline) ECBase::ECDynArray<FloatAttribute>::ECDynArray(const ECDynArray &other)
{
    ECDynArrayCopyAssign(*this, other);
}

// FUNCTION: 0x007B7720
template <>
inline __declspec(noinline) FloatAttributeArray::Attribute(const Attribute &other) : InternalStorage<T>(other.value)
{
}

// FUNCTION: 0x007B77A0
template <> inline __declspec(noinline) FloatAttributeArray::Attribute(const T &value) : InternalStorage<T>(value)
{
}

// FUNCTION: 0x007B7820
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >, SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x007B7860
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >(value)
{
}

// FUNCTION: 0x007BAE00
template <> inline __declspec(noinline) void FloatAttributeArray::SetFromText(void *text)
{
    T values(*GetValueAddress());
    ArrayFromText(text, &values);
    Set(values);
}

// FUNCTION: 0x007BCFB0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >(other.value)
{
}

// FUNCTION: 0x007C3D60
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007C3E60
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<CCWayPoint *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x007C3F10
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CCWayPoint *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<CCWayPoint *> const &value)
    : InternalStorage<ECBase::ECDynArray<CCWayPoint *> >(value)
{
}

// FUNCTION: 0x007C5590
template <>
inline __declspec(noinline) SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007C55F0
template <>
inline __declspec(noinline) void *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    CCCreature *creature = Get();
    if (creature != 0)
    {
        return static_cast<SmartData::SmartObject *>(creature)->GetMemberName(key);
    }
    return &g_emptyString;
}

// FUNCTION: 0x007C5930
template <>
inline __declspec(noinline) void SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::RemoveMember(
    unsigned int key)
{
    CCCreature *creature = *GetValueAddress();
    if (creature != 0)
    {
        static_cast<SmartData::SmartObject *>(creature)->RemoveMember(key);
    }
    NotifyObservers();
}

// FUNCTION: 0x007C5960
template <>
inline __declspec(noinline) void SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::SetMemberName(
    void *name, unsigned int key)
{
    CCCreature **object = GetValueAddress();
    if (*object != 0)
    {
        IAttribute *members = *object;
        members->SetMemberName(name, key);
    }
}

// FUNCTION: 0x007C6940
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007C6A40
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<MapTravelPoint *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x007C6BB0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007C6CB0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<MapLocation *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x007C7230
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<MapLocation *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<MapLocation *> const &value)
    : InternalStorage<ECBase::ECDynArray<MapLocation *> >(value)
{
}

// FUNCTION: 0x007C72B0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<MapTravelPoint *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<MapTravelPoint *> const &value)
    : InternalStorage<ECBase::ECDynArray<MapTravelPoint *> >(value)
{
}

bool AttributeTable::vf20()
{
    return true;
}

void *AttributeTable::GetTextInto(void *out)
{
    return out;
}

double AttributeTable::GetNumber()
{
    return 0.0;
}

Messages::Observable *AttributeTable::GetObservable()
{
    __assume(this != 0);
    return this;
}

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x004137B0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005BDCF0

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x005C5E80

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x00738C90

// the exe folds this trivial body with 0x0091FC50

// the exe folds this trivial body with 0x0091FC50

// the exe folds this trivial body with 0x0091FC50

// the exe folds this trivial body with 0x0091FC50

// the exe folds this trivial body with 0x0091FC50

// the exe folds this trivial body with 0x0091FC50

// the exe folds this trivial body with 0x0091FC50

// the exe folds this trivial body with 0x0091FC50

// the exe folds this trivial body with 0x0091FC50

// the exe folds this trivial body with 0x0091FC50

// the exe folds this trivial body with 0x0091FC50

// the exe folds this trivial body with 0x0091FC50

// the exe folds this trivial body with 0x0091FC50

// the exe folds this trivial body with 0x009BD510

// the exe folds this trivial body with 0x009BD510

// the exe folds this trivial body with 0x009BD510

// the exe folds this trivial body with 0x009BD510

// the exe folds this trivial body with 0x009BD510

// the exe folds this trivial body with 0x009BD510

// the exe folds this trivial body with 0x009BD510

// the exe folds this trivial body with 0x009BD510

// the exe folds this trivial body with 0x009BD510

// the exe folds this trivial body with 0x009BD510

// the exe folds this trivial body with 0x009BD510

// the exe folds this trivial body with 0x009BD510

// the exe folds this trivial body with 0x009BD510

// Folded with 0x00613AB0 in DAOrigins.exe (133B).
template <> ECBase::ECString SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetText()
{
    ECBase::ECString result;
    unsigned int value = Get();
    FormatUIntToWString(&value, &result);
    return result;
}

// FUNCTION: 0x00613AB0
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::GetText()
{
    ECBase::ECString result;
    unsigned int value = Get();
    FormatUIntToWString(&value, &result);
    return result;
}

void EmitDataAttributeSpecializations(void *p)
{
    {
        typedef SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup> EmitAttrT_ExplicitGetText;
        static_cast<EmitAttrT_ExplicitGetText *>(p)->EmitAttrT_ExplicitGetText::GetText();
    }
    {
        typedef SmartData::Attribute<unsigned int, ObjectIDMemberLookup> EmitAttrT_90;
        new (p) EmitAttrT_90(*static_cast<const unsigned int *>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_133;
        new (p) EmitAttrT_133(*static_cast<CCCreature *const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> EmitAttrT_150;
        new (p) EmitAttrT_150(*static_cast<ECBase::ECDynArray<unsigned int> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_155;
        new (p) EmitAttrT_155(*static_cast<ECBase::ECDynArray<CCCreature *> const *>(0));
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_18;
        static_cast<EmitAttrT_18 *>(p)->EmitAttrT_18::~Attribute();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_22;
        new (p) EmitAttrT_22(*static_cast<AbilityInstance *const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage>
            EmitAttrT_49;
        static_cast<EmitAttrT_49 *>(p)->EmitAttrT_49::Get();
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup> EmitAttrT_65;
        static_cast<EmitAttrT_65 *>(p)->EmitAttrT_65::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup> EmitAttrT_87;
        new (p) EmitAttrT_87(*static_cast<GUI::DragData *const *>(0));
    }
    {
        typedef SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup> EmitAttrT_88;
        static_cast<EmitAttrT_88 *>(p)->EmitAttrT_88::~Attribute();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_89;
        static_cast<EmitAttrT_89 *>(p)->EmitAttrT_89::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_91;
        static_cast<EmitAttrT_91 *>(p)->EmitAttrT_91::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_92;
        static_cast<EmitAttrT_92 *>(p)->EmitAttrT_92::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_93;
        static_cast<EmitAttrT_93 *>(p)->EmitAttrT_93::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_94;
        new (p) EmitAttrT_94(*static_cast<ECBase::ECDynArray<GUI::HighlightInfo *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_95;
        static_cast<EmitAttrT_95 *>(p)->EmitAttrT_95::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_96;
        static_cast<EmitAttrT_96 *>(p)->EmitAttrT_96::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_97;
        static_cast<EmitAttrT_97 *>(p)->EmitAttrT_97::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_98;
        new (p) EmitAttrT_98(*static_cast<ECBase::ECDynArray<GUIISOEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_99;
        new (p) EmitAttrT_99(*static_cast<const EmitAttrT_99 *>(0));
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup> EmitAttrT_100;
        static_cast<EmitAttrT_100 *>(p)->EmitAttrT_100::operator+=(static_cast<int>(0));
    }
    {
        typedef SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>
            EmitAttrT_101;
        new (p) EmitAttrT_101(*static_cast<GUI::GUICommunityFeatures::GUIAchievementInfo *const *>(0));
    }
    {
        typedef SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>
            EmitAttrT_102;
        static_cast<EmitAttrT_102 *>(p)->EmitAttrT_102::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_103;
        static_cast<EmitAttrT_103 *>(p)->EmitAttrT_103::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_104;
        static_cast<EmitAttrT_104 *>(p)->EmitAttrT_104::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_105;
        static_cast<EmitAttrT_105 *>(p)->EmitAttrT_105::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_106;
        static_cast<EmitAttrT_106 *>(p)->EmitAttrT_106::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_107;
        static_cast<EmitAttrT_107 *>(p)->EmitAttrT_107::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_108;
        static_cast<EmitAttrT_108 *>(p)->EmitAttrT_108::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_109;
        new (p) EmitAttrT_109(*static_cast<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_110;
        new (p) EmitAttrT_110(*static_cast<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> const *>(0));
    }
    {
        typedef SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>
            EmitAttrT_111;
        new (p) EmitAttrT_111(*static_cast<const EmitAttrT_111 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_112;
        new (p) EmitAttrT_112(*static_cast<const EmitAttrT_112 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_113;
        new (p) EmitAttrT_113(*static_cast<const EmitAttrT_113 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup> EmitAttrT_114;
        static_cast<EmitAttrT_114 *>(p)->EmitAttrT_114::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup> EmitAttrT_115;
        static_cast<EmitAttrT_115 *>(p)->EmitAttrT_115::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup> EmitAttrT_116;
        static_cast<EmitAttrT_116 *>(p)->EmitAttrT_116::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup> EmitAttrT_117;
        new (p) EmitAttrT_117(*static_cast<ECBase::ECDynArray<Alert *> const *>(0));
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_118;
        new (p) EmitAttrT_118(*static_cast<const EmitAttrT_118 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_119;
        static_cast<EmitAttrT_119 *>(p)->EmitAttrT_119::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_120;
        static_cast<EmitAttrT_120 *>(p)->EmitAttrT_120::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_121;
        static_cast<EmitAttrT_121 *>(p)->EmitAttrT_121::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_122;
        static_cast<EmitAttrT_122 *>(p)->EmitAttrT_122::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_123;
        static_cast<EmitAttrT_123 *>(p)->EmitAttrT_123::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_124;
        static_cast<EmitAttrT_124 *>(p)->EmitAttrT_124::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_125;
        static_cast<EmitAttrT_125 *>(p)->EmitAttrT_125::~Attribute();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_126;
        static_cast<EmitAttrT_126 *>(p)->EmitAttrT_126::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_127;
        static_cast<EmitAttrT_127 *>(p)->EmitAttrT_127::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<IntArray, SmartData::IndexedMemberLookup> EmitAttrT_128;
        static_cast<EmitAttrT_128 *>(p)->EmitAttrT_128::FindMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_129;
        new (p) EmitAttrT_129(*static_cast<ECBase::ECDynArray<AbilityInstance *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_130;
        new (p) EmitAttrT_130(*static_cast<ECBase::ECDynArray<AbilityGUIInfo *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup>
            EmitAttrT_131;
        static_cast<EmitAttrT_131 *>(p)->EmitAttrT_131::Set(
            *static_cast<const ECBase::ECDynArray<AbilityInstanceAttribute> *>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_132;
        static_cast<EmitAttrT_132 *>(p)->EmitAttrT_132::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_134;
        static_cast<EmitAttrT_134 *>(p)->EmitAttrT_134::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_135;
        static_cast<EmitAttrT_135 *>(p)->EmitAttrT_135::FindMember(static_cast<unsigned int>(0));
    }
    {
        typedef CreatureAttribute EmitAttrT_136;
        static_cast<EmitAttrT_136 *>(p)->EmitAttrT_136::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_137;
        static_cast<EmitAttrT_137 *>(p)->EmitAttrT_137::~Attribute();
    }
    {
        typedef CreatureAttribute EmitAttrT_138;
        static_cast<EmitAttrT_138 *>(p)->EmitAttrT_138::AddMember(static_cast<unsigned int>(0), static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> EmitAttrT_139;
        static_cast<EmitAttrT_139 *>(p)->EmitAttrT_139::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_140;
        static_cast<EmitAttrT_140 *>(p)->EmitAttrT_140::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_141;
        static_cast<EmitAttrT_141 *>(p)->EmitAttrT_141::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_142;
        static_cast<EmitAttrT_142 *>(p)->EmitAttrT_142::FindMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_143;
        static_cast<EmitAttrT_143 *>(p)->EmitAttrT_143::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_144;
        static_cast<EmitAttrT_144 *>(p)->EmitAttrT_144::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_145;
        static_cast<EmitAttrT_145 *>(p)->EmitAttrT_145::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_146;
        static_cast<EmitAttrT_146 *>(p)->EmitAttrT_146::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_147;
        static_cast<EmitAttrT_147 *>(p)->EmitAttrT_147::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_148;
        static_cast<EmitAttrT_148 *>(p)->EmitAttrT_148::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_149;
        static_cast<EmitAttrT_149 *>(p)->EmitAttrT_149::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_151;
        new (p) EmitAttrT_151(
            *static_cast<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_152;
        new (p) EmitAttrT_152(*static_cast<ECBase::ECDynArray<PartyPickerEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_153;
        new (p) EmitAttrT_153(*static_cast<ECBase::ECDynArray<PartyMemberApproval *> const *>(0));
    }
    {
        typedef BoolAttributeArray EmitAttrT_154;
        static_cast<EmitAttrT_154 *>(p)->EmitAttrT_154::Set(*static_cast<const ECBase::ECDynArray<BoolAttribute> *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_156;
        static_cast<EmitAttrT_156 *>(p)->EmitAttrT_156::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_162;
        static_cast<EmitAttrT_162 *>(p)->EmitAttrT_162::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_163;
        static_cast<EmitAttrT_163 *>(p)->EmitAttrT_163::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_164;
        new (p) EmitAttrT_164(*static_cast<ECBase::ECDynArray<Tutorial *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_165;
        new (p) EmitAttrT_165(*static_cast<const EmitAttrT_165 *>(0));
    }
    {
        typedef ExternalStringAttribute EmitAttrT_166;
        static_cast<EmitAttrT_166 *>(p)->EmitAttrT_166::Set(*static_cast<const ECBase::ECString *>(0));
    }
    {
        typedef ExternalStringAttribute EmitAttrT_167;
        static_cast<EmitAttrT_167 *>(p)->EmitAttrT_167::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef ExternalStringAttribute EmitAttrT_168;
        static_cast<EmitAttrT_168 *>(p)->EmitAttrT_168::GetText();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_169;
        static_cast<EmitAttrT_169 *>(p)->EmitAttrT_169::~Attribute();
    }
    {
        typedef SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup> EmitAttrT_171;
        new (p) EmitAttrT_171(*static_cast<PortraitProperties *const *>(0));
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_172;
        static_cast<EmitAttrT_172 *>(p)->EmitAttrT_172::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_173;
        static_cast<EmitAttrT_173 *>(p)->EmitAttrT_173::GetOwner();
    }
    {
        typedef SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> EmitAttrT_174;
        new (p) EmitAttrT_174(*static_cast<CCCreatureStats *const *>(0));
    }
    {
        typedef IntAttribute EmitAttrT_175;
        static_cast<EmitAttrT_175 *>(p)->EmitAttrT_175::SetFromAttribute(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_176;
        new (p) EmitAttrT_176(*static_cast<Equipment *const *>(0));
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_177;
        static_cast<EmitAttrT_177 *>(p)->EmitAttrT_177::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup> EmitAttrT_178;
        new (p) EmitAttrT_178(*static_cast<Inventory *const *>(0));
    }
    {
        typedef SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup> EmitAttrT_179;
        new (p) EmitAttrT_179(*static_cast<PartyTactics *const *>(0));
    }
    {
        typedef SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup> EmitAttrT_180;
        static_cast<EmitAttrT_180 *>(p)->EmitAttrT_180::~Attribute();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_181;
        static_cast<EmitAttrT_181 *>(p)->EmitAttrT_181::FindMember(static_cast<unsigned int>(0));
    }
    {
        typedef AbilityInstanceAttribute EmitAttrT_182;
        static_cast<EmitAttrT_182 *>(p)->EmitAttrT_182::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> EmitAttrT_183;
        static_cast<EmitAttrT_183 *>(p)->EmitAttrT_183::~Attribute();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_184;
        static_cast<EmitAttrT_184 *>(p)->EmitAttrT_184::RemoveMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_185;
        static_cast<EmitAttrT_185 *>(p)->EmitAttrT_185::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_186;
        static_cast<EmitAttrT_186 *>(p)->EmitAttrT_186::~Attribute();
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_187;
        static_cast<EmitAttrT_187 *>(p)->EmitAttrT_187::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_188;
        static_cast<EmitAttrT_188 *>(p)->EmitAttrT_188::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup> EmitAttrT_189;
        static_cast<EmitAttrT_189 *>(p)->EmitAttrT_189::~Attribute();
    }
    {
        typedef SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup> EmitAttrT_190;
        static_cast<EmitAttrT_190 *>(p)->EmitAttrT_190::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup> EmitAttrT_191;
        static_cast<EmitAttrT_191 *>(p)->EmitAttrT_191::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup> EmitAttrT_192;
        static_cast<EmitAttrT_192 *>(p)->EmitAttrT_192::~Attribute();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_193;
        static_cast<EmitAttrT_193 *>(p)->EmitAttrT_193::AddMember(static_cast<unsigned int>(0), static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_194;
        static_cast<EmitAttrT_194 *>(p)->EmitAttrT_194::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_195;
        static_cast<EmitAttrT_195 *>(p)->EmitAttrT_195::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_196;
        static_cast<EmitAttrT_196 *>(p)->EmitAttrT_196::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_197;
        static_cast<EmitAttrT_197 *>(p)->EmitAttrT_197::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_198;
        static_cast<EmitAttrT_198 *>(p)->EmitAttrT_198::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_199;
        static_cast<EmitAttrT_199 *>(p)->EmitAttrT_199::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_200;
        static_cast<EmitAttrT_200 *>(p)->EmitAttrT_200::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_201;
        static_cast<EmitAttrT_201 *>(p)->EmitAttrT_201::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_202;
        static_cast<EmitAttrT_202 *>(p)->EmitAttrT_202::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_203;
        static_cast<EmitAttrT_203 *>(p)->EmitAttrT_203::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_204;
        static_cast<EmitAttrT_204 *>(p)->EmitAttrT_204::~Attribute();
    }
    {
        typedef ShortAttributeArray EmitAttrT_205;
        static_cast<EmitAttrT_205 *>(p)->EmitAttrT_205::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<SmartData::ShortArray, SmartData::IndexedMemberLookup> EmitAttrT_206;
        static_cast<EmitAttrT_206 *>(p)->EmitAttrT_206::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_207;
        new (p) EmitAttrT_207(*static_cast<ECBase::ECDynArray<CCreatureAttribute *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_208;
        new (p) EmitAttrT_208(*static_cast<ECBase::ECDynArray<ClassRank *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_209;
        new (p) EmitAttrT_209(*static_cast<ECBase::ECDynArray<EffectGUIInfo *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_210;
        new (p) EmitAttrT_210(
            *static_cast<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> > const *>(0));
    }
    {
        typedef ShortAttributeArray EmitAttrT_211;
        static_cast<EmitAttrT_211 *>(p)->EmitAttrT_211::Set(
            *static_cast<const ECBase::ECDynArray<ShortAttribute> *>(0));
    }
    {
        typedef ShortAttributeArray EmitAttrT_212;
        static_cast<EmitAttrT_212 *>(p)->EmitAttrT_212::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup> EmitAttrT_213;
        static_cast<EmitAttrT_213 *>(p)->EmitAttrT_213::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup> EmitAttrT_224;
        new (p) EmitAttrT_224(*static_cast<unsigned short const *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup> EmitAttrT_225;
        static_cast<EmitAttrT_225 *>(p)->EmitAttrT_225::~Attribute();
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup> EmitAttrT_226;
        static_cast<EmitAttrT_226 *>(p)->EmitAttrT_226::GetNumber();
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup> EmitAttrT_227;
        static_cast<EmitAttrT_227 *>(p)->EmitAttrT_227::SetFromAttribute(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup> EmitAttrT_228;
        new (p) EmitAttrT_228(*static_cast<JournalEntry *const *>(0));
    }
    {
        typedef SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup> EmitAttrT_229;
        static_cast<EmitAttrT_229 *>(p)->EmitAttrT_229::~Attribute();
    }
    {
        typedef SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup> EmitAttrT_230;
        new (p) EmitAttrT_230(*static_cast<ChanterBoard *const *>(0));
    }
    {
        typedef SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup> EmitAttrT_231;
        static_cast<EmitAttrT_231 *>(p)->EmitAttrT_231::~Attribute();
    }
    {
        typedef TlkAttribute EmitAttrT_232;
        new (p) EmitAttrT_232(*static_cast<const EmitAttrT_232 *>(0));
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup> EmitAttrT_233;
        static_cast<EmitAttrT_233 *>(p)->EmitAttrT_233::operator=(*static_cast<const EmitAttrT_233 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_234;
        static_cast<EmitAttrT_234 *>(p)->EmitAttrT_234::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_235;
        static_cast<EmitAttrT_235 *>(p)->EmitAttrT_235::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_236;
        static_cast<EmitAttrT_236 *>(p)->EmitAttrT_236::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_237;
        static_cast<EmitAttrT_237 *>(p)->EmitAttrT_237::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_238;
        static_cast<EmitAttrT_238 *>(p)->EmitAttrT_238::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_239;
        static_cast<EmitAttrT_239 *>(p)->EmitAttrT_239::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_240;
        static_cast<EmitAttrT_240 *>(p)->EmitAttrT_240::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_241;
        static_cast<EmitAttrT_241 *>(p)->EmitAttrT_241::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_242;
        static_cast<EmitAttrT_242 *>(p)->EmitAttrT_242::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_243;
        static_cast<EmitAttrT_243 *>(p)->EmitAttrT_243::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_244;
        static_cast<EmitAttrT_244 *>(p)->EmitAttrT_244::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_245;
        static_cast<EmitAttrT_245 *>(p)->EmitAttrT_245::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_246;
        static_cast<EmitAttrT_246 *>(p)->EmitAttrT_246::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_247;
        static_cast<EmitAttrT_247 *>(p)->EmitAttrT_247::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_248;
        static_cast<EmitAttrT_248 *>(p)->EmitAttrT_248::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_249;
        static_cast<EmitAttrT_249 *>(p)->EmitAttrT_249::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_250;
        static_cast<EmitAttrT_250 *>(p)->EmitAttrT_250::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_251;
        static_cast<EmitAttrT_251 *>(p)->EmitAttrT_251::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_252;
        static_cast<EmitAttrT_252 *>(p)->EmitAttrT_252::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_253;
        static_cast<EmitAttrT_253 *>(p)->EmitAttrT_253::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_254;
        static_cast<EmitAttrT_254 *>(p)->EmitAttrT_254::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_255;
        static_cast<EmitAttrT_255 *>(p)->EmitAttrT_255::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_256;
        static_cast<EmitAttrT_256 *>(p)->EmitAttrT_256::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_257;
        static_cast<EmitAttrT_257 *>(p)->EmitAttrT_257::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_258;
        static_cast<EmitAttrT_258 *>(p)->EmitAttrT_258::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_259;
        static_cast<EmitAttrT_259 *>(p)->EmitAttrT_259::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_260;
        static_cast<EmitAttrT_260 *>(p)->EmitAttrT_260::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_261;
        static_cast<EmitAttrT_261 *>(p)->EmitAttrT_261::~Attribute();
    }
    SmartData::operator==(*static_cast<const SmartData::Attribute<TlkString> *>(0),
                          *static_cast<const SmartData::Attribute<TlkString> *>(0));
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_262;
        static_cast<EmitAttrT_262 *>(p)->EmitAttrT_262::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<SmartData::TlkArray, SmartData::IndexedMemberLookup> EmitAttrT_263;
        static_cast<EmitAttrT_263 *>(p)->EmitAttrT_263::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_264;
        static_cast<EmitAttrT_264 *>(p)->EmitAttrT_264::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_265;
        static_cast<EmitAttrT_265 *>(p)->EmitAttrT_265::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_266;
        new (p) EmitAttrT_266(*static_cast<ECBase::ECDynArray<ChanterEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_267;
        new (p) EmitAttrT_267(
            *static_cast<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> > const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_268;
        static_cast<EmitAttrT_268 *>(p)->EmitAttrT_268::Set(*static_cast<const EmitAttrT_268::T *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_269;
        new (p) EmitAttrT_269(*static_cast<ECBase::ECDynArray<CodexEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_270;
        new (p) EmitAttrT_270(*static_cast<ECBase::ECDynArray<ConversationLine *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_271;
        new (p) EmitAttrT_271(*static_cast<ECBase::ECDynArray<JournalEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_272;
        new (p) EmitAttrT_272(*static_cast<ECBase::ECDynArray<PlotGroup *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_273;
        new (p) EmitAttrT_273(*static_cast<ECBase::ECDynArray<CodexGroup *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_274;
        new (p) EmitAttrT_274(*static_cast<ECBase::ECDynArray<CCObject *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_275;
        new (p) EmitAttrT_275(*static_cast<ECBase::ECDynArray<PlotTip *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_276;
        new (p) EmitAttrT_276(*static_cast<ECBase::ECDynArray<ConversationRecord *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_277;
        static_cast<EmitAttrT_277 *>(p)->EmitAttrT_277::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup> EmitAttrT_278;
        static_cast<EmitAttrT_278 *>(p)->EmitAttrT_278::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup> EmitAttrT_279;
        new (p) EmitAttrT_279(*static_cast<const EmitAttrT_279 *>(0));
    }
    {
        typedef SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup> EmitAttrT_280;
        new (p) EmitAttrT_280(*static_cast<const EmitAttrT_280 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_281;
        new (p) EmitAttrT_281(*static_cast<const EmitAttrT_281 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_282;
        new (p) EmitAttrT_282(*static_cast<const EmitAttrT_282 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_283;
        new (p) EmitAttrT_283(*static_cast<const EmitAttrT_283 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_284;
        new (p) EmitAttrT_284(*static_cast<const EmitAttrT_284 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_285;
        new (p) EmitAttrT_285(*static_cast<const EmitAttrT_285 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_286;
        new (p) EmitAttrT_286(*static_cast<const EmitAttrT_286 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_287;
        static_cast<EmitAttrT_287 *>(p)->EmitAttrT_287::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_288;
        static_cast<EmitAttrT_288 *>(p)->EmitAttrT_288::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_289;
        new (p) EmitAttrT_289(*static_cast<ECBase::ECDynArray<ArmyInfo *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_290;
        new (p) EmitAttrT_290(*static_cast<const EmitAttrT_290 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_291;
        static_cast<EmitAttrT_291 *>(p)->EmitAttrT_291::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup> EmitAttrT_292;
        static_cast<EmitAttrT_292 *>(p)->EmitAttrT_292::~Attribute();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_293;
        static_cast<EmitAttrT_293 *>(p)->EmitAttrT_293::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_294;
        static_cast<EmitAttrT_294 *>(p)->EmitAttrT_294::GetMemberCount();
    }
    {
        typedef CreatureAttribute EmitAttrT_295;
        static_cast<EmitAttrT_295 *>(p)->EmitAttrT_295::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_296;
        new (p) EmitAttrT_296(*static_cast<const EmitAttrT_296 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_297;
        static_cast<EmitAttrT_297 *>(p)->EmitAttrT_297::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_298;
        static_cast<EmitAttrT_298 *>(p)->EmitAttrT_298::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_299;
        static_cast<EmitAttrT_299 *>(p)->EmitAttrT_299::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_300;
        static_cast<EmitAttrT_300 *>(p)->EmitAttrT_300::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_301;
        new (p) EmitAttrT_301(*static_cast<ECBase::ECDynArray<GUI::Ingredient *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_302;
        new (p) EmitAttrT_302(*static_cast<ECBase::ECDynArray<GUI::Recipe *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_303;
        new (p) EmitAttrT_303(*static_cast<const EmitAttrT_303 *>(0));
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> EmitAttrT_304;
        static_cast<EmitAttrT_304 *>(p)->EmitAttrT_304::~Attribute();
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> EmitAttrT_305;
        static_cast<EmitAttrT_305 *>(p)->EmitAttrT_305::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> EmitAttrT_306;
        static_cast<EmitAttrT_306 *>(p)->EmitAttrT_306::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> EmitAttrT_307;
        new (p) EmitAttrT_307(*static_cast<const EmitAttrT_307 *>(0));
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> EmitAttrT_308;
        static_cast<EmitAttrT_308 *>(p)->EmitAttrT_308::FindMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> EmitAttrT_309;
        static_cast<EmitAttrT_309 *>(p)->EmitAttrT_309::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_315;
        static_cast<EmitAttrT_315 *>(p)->EmitAttrT_315::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_316;
        static_cast<EmitAttrT_316 *>(p)->EmitAttrT_316::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_317;
        static_cast<EmitAttrT_317 *>(p)->EmitAttrT_317::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_318;
        static_cast<EmitAttrT_318 *>(p)->EmitAttrT_318::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_319;
        new (p) EmitAttrT_319(*static_cast<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_320;
        new (p) EmitAttrT_320(*static_cast<const EmitAttrT_320 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_321;
        static_cast<EmitAttrT_321 *>(p)->EmitAttrT_321::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_322;
        static_cast<EmitAttrT_322 *>(p)->EmitAttrT_322::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_323;
        static_cast<EmitAttrT_323 *>(p)->EmitAttrT_323::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_324;
        new (p) EmitAttrT_324(*static_cast<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_325;
        new (p) EmitAttrT_325(*static_cast<const EmitAttrT_325 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_326;
        static_cast<EmitAttrT_326 *>(p)->EmitAttrT_326::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_327;
        static_cast<EmitAttrT_327 *>(p)->EmitAttrT_327::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_328;
        static_cast<EmitAttrT_328 *>(p)->EmitAttrT_328::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_329;
        new (p) EmitAttrT_329(*static_cast<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_330;
        new (p) EmitAttrT_330(*static_cast<const EmitAttrT_330 *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup> EmitAttrT_331;
        new (p) EmitAttrT_331(*static_cast<unsigned char const *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup> EmitAttrT_332;
        static_cast<EmitAttrT_332 *>(p)->EmitAttrT_332::~Attribute();
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup> EmitAttrT_333;
        static_cast<EmitAttrT_333 *>(p)->EmitAttrT_333::Set(static_cast<bool>(0));
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup> EmitAttrT_334;
        static_cast<EmitAttrT_334 *>(p)->EmitAttrT_334::GetNumber();
    }
    {
        typedef SmartData::Attribute<bool> EmitAttrT_335;
        static_cast<EmitAttrT_335 *>(p)->EmitAttrT_335::SetFromAttribute(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_336;
        new (p) EmitAttrT_336(*static_cast<const float *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_337;
        static_cast<EmitAttrT_337 *>(p)->EmitAttrT_337::~Attribute();
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_338;
        static_cast<EmitAttrT_338 *>(p)->EmitAttrT_338::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_339;
        static_cast<EmitAttrT_339 *>(p)->EmitAttrT_339::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_340;
        static_cast<EmitAttrT_340 *>(p)->EmitAttrT_340::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_341;
        static_cast<EmitAttrT_341 *>(p)->EmitAttrT_341::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_342;
        static_cast<EmitAttrT_342 *>(p)->EmitAttrT_342::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_343;
        static_cast<EmitAttrT_343 *>(p)->EmitAttrT_343::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_344;
        static_cast<EmitAttrT_344 *>(p)->EmitAttrT_344::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_345;
        new (p) EmitAttrT_345(*static_cast<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_346;
        new (p) EmitAttrT_346(*static_cast<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_347;
        new (p) EmitAttrT_347(*static_cast<const EmitAttrT_347 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_348;
        new (p) EmitAttrT_348(*static_cast<const EmitAttrT_348 *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup> EmitAttrT_349;
        static_cast<EmitAttrT_349 *>(p)->EmitAttrT_349::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup> EmitAttrT_350;
        static_cast<EmitAttrT_350 *>(p)->EmitAttrT_350::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup> EmitAttrT_351;
        new (p) EmitAttrT_351(*static_cast<Backpack *const *>(0));
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_352;
        static_cast<EmitAttrT_352 *>(p)->EmitAttrT_352::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_353;
        static_cast<EmitAttrT_353 *>(p)->EmitAttrT_353::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup> EmitAttrT_354;
        new (p) EmitAttrT_354(*static_cast<PlotItems *const *>(0));
    }
    {
        typedef SmartData::Attribute<Money *, SmartData::PointerMemberLookup> EmitAttrT_355;
        new (p) EmitAttrT_355(*static_cast<Money *const *>(0));
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_356;
        static_cast<EmitAttrT_356 *>(p)->EmitAttrT_356::FindMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup> EmitAttrT_357;
        static_cast<EmitAttrT_357 *>(p)->EmitAttrT_357::~Attribute();
    }
    {
        typedef SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup> EmitAttrT_358;
        static_cast<EmitAttrT_358 *>(p)->EmitAttrT_358::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup> EmitAttrT_359;
        static_cast<EmitAttrT_359 *>(p)->EmitAttrT_359::~Attribute();
    }
    {
        typedef SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup> EmitAttrT_360;
        static_cast<EmitAttrT_360 *>(p)->EmitAttrT_360::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<Money *, SmartData::PointerMemberLookup> EmitAttrT_361;
        static_cast<EmitAttrT_361 *>(p)->EmitAttrT_361::~Attribute();
    }
    {
        typedef SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup> EmitAttrT_362;
        static_cast<EmitAttrT_362 *>(p)->EmitAttrT_362::~Attribute();
    }
    {
        typedef SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup> EmitAttrT_363;
        static_cast<EmitAttrT_363 *>(p)->EmitAttrT_363::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_364;
        new (p) EmitAttrT_364(*static_cast<const ECBase::ECString *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_365;
        new (p) EmitAttrT_365(*static_cast<const EmitAttrT_365 *>(0));
    }
    {
        typedef SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup> EmitAttrT_366;
        new (p) EmitAttrT_366(*static_cast<const EmitAttrT_366 *>(0));
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_367;
        static_cast<EmitAttrT_367 *>(p)->EmitAttrT_367::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<Ability *, SmartData::PointerMemberLookup> EmitAttrT_368;
        static_cast<EmitAttrT_368 *>(p)->EmitAttrT_368::~Attribute();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_369;
        static_cast<EmitAttrT_369 *>(p)->EmitAttrT_369::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_372;
        static_cast<EmitAttrT_372 *>(p)->EmitAttrT_372::GetMemberCount();
    }
    {
        typedef UnsignedAttributeArray EmitAttrT_373;
        new (p) EmitAttrT_373(*static_cast<const EmitAttrT_373 *>(0));
    }
    {
        typedef UnsignedAttributeArray EmitAttrT_374;
        new (p) EmitAttrT_374(*static_cast<const EmitAttrT_374::T *>(0));
    }
    {
        typedef UnsignedAttributeArray EmitAttrT_376;
        static_cast<EmitAttrT_376 *>(p)->EmitAttrT_376::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_381;
        static_cast<EmitAttrT_381 *>(p)->EmitAttrT_381::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_382;
        static_cast<EmitAttrT_382 *>(p)->EmitAttrT_382::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_383;
        static_cast<EmitAttrT_383 *>(p)->EmitAttrT_383::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_384;
        static_cast<EmitAttrT_384 *>(p)->EmitAttrT_384::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef FloatAttributeArray EmitAttrT_385;
        new (p) EmitAttrT_385(*static_cast<const EmitAttrT_385 *>(0));
    }
    {
        typedef FloatAttributeArray EmitAttrT_386;
        new (p) EmitAttrT_386(*static_cast<const EmitAttrT_386::T *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_387;
        static_cast<EmitAttrT_387 *>(p)->EmitAttrT_387::Set(*static_cast<const EmitAttrT_387::T *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_388;
        new (p) EmitAttrT_388(*static_cast<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> const *>(0));
    }
    {
        typedef FloatAttributeArray EmitAttrT_389;
        static_cast<EmitAttrT_389 *>(p)->EmitAttrT_389::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_390;
        new (p) EmitAttrT_390(*static_cast<const EmitAttrT_390 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_391;
        static_cast<EmitAttrT_391 *>(p)->EmitAttrT_391::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_392;
        static_cast<EmitAttrT_392 *>(p)->EmitAttrT_392::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_393;
        new (p) EmitAttrT_393(*static_cast<ECBase::ECDynArray<CCWayPoint *> const *>(0));
    }
    {
        typedef SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup> EmitAttrT_394;
        static_cast<EmitAttrT_394 *>(p)->EmitAttrT_394::~Attribute();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_395;
        static_cast<EmitAttrT_395 *>(p)->EmitAttrT_395::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_396;
        static_cast<EmitAttrT_396 *>(p)->EmitAttrT_396::RemoveMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_397;
        static_cast<EmitAttrT_397 *>(p)->EmitAttrT_397::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_398;
        static_cast<EmitAttrT_398 *>(p)->EmitAttrT_398::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_399;
        static_cast<EmitAttrT_399 *>(p)->EmitAttrT_399::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_400;
        static_cast<EmitAttrT_400 *>(p)->EmitAttrT_400::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_401;
        static_cast<EmitAttrT_401 *>(p)->EmitAttrT_401::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_402;
        new (p) EmitAttrT_402(*static_cast<ECBase::ECDynArray<MapLocation *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_403;
        new (p) EmitAttrT_403(*static_cast<ECBase::ECDynArray<MapTravelPoint *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_406;
        static_cast<EmitAttrT_406 *>(p)->EmitAttrT_406::Set(
            *static_cast<const ECBase::ECDynArray<GUI::HighlightInfo *> *>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_774;
        new (p) EmitAttrT_774(
            *static_cast<
                ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > const *>(
                0));
    }
    {
        typedef ObjectIDAttribute EmitAttrT_775;
        static_cast<EmitAttrT_775 *>(p)->EmitAttrT_775::~Attribute();
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_777;
        static_cast<EmitAttrT_777 *>(p)->EmitAttrT_777::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_778;
        static_cast<EmitAttrT_778 *>(p)->EmitAttrT_778::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_779;
        static_cast<EmitAttrT_779 *>(p)->EmitAttrT_779::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_788;
        ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *(EmitAttrT_788::*volatile fn)() =
            &EmitAttrT_788::GetValueAddressForChange;
        (void)fn;
    }
}
