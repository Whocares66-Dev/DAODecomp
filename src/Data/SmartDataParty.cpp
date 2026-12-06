// Pure Bucket A SmartData cluster 0x00631910..0x00636850 (33 fns, span 0x4F40).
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

#include <sstream>
#include <stddef.h>
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/IndexedPointerMemberLookup.h"

namespace ECBase
{
template <>
__forceinline void ECDynArrayResizeDefault(
    std::vector<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase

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

extern NullAttribute g_nullAttribute;
} // namespace SmartData

inline void *operator new(unsigned int size, SmartData::UIntArray *c) throw()
{
    SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray> *p =
        static_cast<SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray> *>(::operator new(size));
    if (p)
        p->container = c;
    return p;
}

template <>
inline __declspec(noinline) unsigned char SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::Get() const
    throw()
{
    return this->value;
}

template <> void SmartData::Attribute<int, SmartData::NoMemberLookup>::SetFromText(void *text);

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

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup> *SmartData::
    Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::Set(
        const ECBase::ECDynArray<GUI::HighlightInfo *> &value);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCCreature *> >::GetMemberName(
    ECBase::ECDynArray<CCCreature *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityGUIInfo *> >::GetMemberName(
    ECBase::ECDynArray<AbilityGUIInfo *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityInstance *> >::GetMemberName(
    ECBase::ECDynArray<AbilityInstance *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Alert *> >::GetMemberName(
    ECBase::ECDynArray<Alert *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >::
    GetMemberName(ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >::GetMemberName(
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUIISOEntry *> >::GetMemberName(
    ECBase::ECDynArray<GUIISOEntry *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::HighlightInfo *> >::GetMemberName(
    ECBase::ECDynArray<GUI::HighlightInfo *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ModuleInfo *> >::GetMemberName(
    ECBase::ECDynArray<ModuleInfo *> *array, unsigned int index);

template <> void *ExplicitObjectIDMemberLookup<unsigned int>::GetMemberName(void *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCOffer *> >::GetMemberName(
    ECBase::ECDynArray<PRCOffer *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::GetMemberName(
    ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetMemberName(
    ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Recipe *> >::GetMemberName(
    ECBase::ECDynArray<GUI::Recipe *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Ingredient *> >::GetMemberName(
    ECBase::ECDynArray<GUI::Ingredient *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ArmyInfo *> >::GetMemberName(
    ECBase::ECDynArray<ArmyInfo *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PlotTip *> >::GetMemberName(
    ECBase::ECDynArray<PlotTip *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCObject *> >::GetMemberName(
    ECBase::ECDynArray<CCObject *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationLine *> >::GetMemberName(
    ECBase::ECDynArray<ConversationLine *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexEntry *> >::GetMemberName(
    ECBase::ECDynArray<CodexEntry *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ChanterEntry *> >::GetMemberName(
    ECBase::ECDynArray<ChanterEntry *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationRecord *> >::GetMemberName(
    ECBase::ECDynArray<ConversationRecord *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexGroup *> >::GetMemberName(
    ECBase::ECDynArray<CodexGroup *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PlotGroup *> >::GetMemberName(
    ECBase::ECDynArray<PlotGroup *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<JournalEntry *> >::GetMemberName(
    ECBase::ECDynArray<JournalEntry *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<HeroInfo *> >::GetMemberName(
    ECBase::ECDynArray<HeroInfo *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<SaveFileInfo *> >::GetMemberName(
    ECBase::ECDynArray<SaveFileInfo *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo *> >::GetMemberName(
    ECBase::ECDynArray<EffectGUIInfo *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank *> >::GetMemberName(
    ECBase::ECDynArray<ClassRank *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute *> >::GetMemberName(
    ECBase::ECDynArray<CCreatureAttribute *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<Inventory *>::GetMemberName(Inventory *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<Equipment *>::GetMemberName(Equipment *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Tutorial *> >::GetMemberName(
    ECBase::ECDynArray<Tutorial *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Response *> >::GetMemberName(
    ECBase::ECDynArray<Response *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyMemberApproval *> >::GetMemberName(
    ECBase::ECDynArray<PartyMemberApproval *> *array, unsigned int index);

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry *> >::GetMemberName(
    ECBase::ECDynArray<PartyPickerEntry *> *array, unsigned int index);

typedef SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup> AttributeTable;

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

// FUNCTION: 0x00631BB0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCCreature *> >::GetMemberName(
    ECBase::ECDynArray<CCCreature *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x00631C30
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCCreature *> >::GetMemberName(GetValueAddress(),
                                                                                                   key);
}

// From src/Data/0x00631C50_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00631C50
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> > *iterator =
        (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> > *)operator new(
            sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> >));
    if (iterator)
    {
        iterator->view = (ECBase::ECDynArray<CCCreature *> *)((char *)this + 0xc);
        iterator = new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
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

// FUNCTION: 0x00632360
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry *> >::GetMemberName(
    ECBase::ECDynArray<PartyPickerEntry *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString *)&s_name)->IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006323E0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry *> >::GetMemberName(
        GetValueAddress(), key);
}

// From src/Data/0x00632400_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00632400
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyPickerEntry *> > Iterator;
    Iterator *iterator = (Iterator *)::operator new(sizeof(Iterator));
    if (iterator)
    {
        iterator->view = (ECBase::ECDynArray<PartyPickerEntry *> *)((char *)this + 0xc);
        iterator->Iterator::PointerArrayMemberIteratorImpl();
        iterator->index = 0;
        return iterator;
    }
    return 0;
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

// FUNCTION: 0x00632470
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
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

// FUNCTION: 0x00632570
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PartyMemberApproval *> >::GetMemberName(GetValueAddress(),
                                                                                                 key);
}

// From src/Data/0x00632590_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00632590
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyMemberApproval *> > Iter;
    Iter *p = (Iter *)::operator new(0xc);
    if (p != 0)
    {
        p->view = (ECBase::ECDynArray<PartyMemberApproval *> *)((char *)this + 0xc);
        p->Iter::PointerArrayMemberIteratorImpl();
        p->index = 0;
        return p;
    }
    return 0;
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

// From src/Data/0x00633600_SmartData_ArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x00633600
template <> void *SmartData::ArrayMemberIteratorImpl<SmartData::BoolArray>::GetValue()
{
    return (void *)&(*container)[index];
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

namespace SmartData
{
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyMemberApproval *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyPickerEntry *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
} // namespace SmartData

void ConstructPointerArrayIterator5(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> >;
}
void ConstructPointerArrayIterator36(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyMemberApproval *> >;
}
void ConstructPointerArrayIterator37(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyPickerEntry *> >;
}

namespace SmartData
{
template <class T> bool ArrayMemberIteratorImpl<T>::IsValid()
{
    return index >= 0 && index < (int)container->size();
}
template class ArrayMemberIteratorImpl<BoolArray>;
} // namespace SmartData

void EmitSmartDataPartySpecializations(void *p)
{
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
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_12;
        static_cast<EmitAttrT_12 *>(p)->EmitAttrT_12::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_13;
        static_cast<EmitAttrT_13 *>(p)->EmitAttrT_13::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_14;
        static_cast<EmitAttrT_14 *>(p)->EmitAttrT_14::CreateMemberIterator();
    }
}

// FUNCTION: 0x0062F560 ECBase::ECDynArray<CCCreature *>::operator[]

// FUNCTION: 0x00632AF0 std::vector<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::erase

// FUNCTION: 0x00634DB0 SmartData::ArrayFromText<ECBase::ECDynArray<unsigned int> >

// FUNCTION: 0x006362E0 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x00633D90 ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x00633DF0 ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator=
