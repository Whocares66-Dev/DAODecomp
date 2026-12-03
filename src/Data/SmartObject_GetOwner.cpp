// The original translation unit of the object 0x005C5A60..0x005C5E20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SmartData/SmartObject.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo SmartData::SmartObject::s_classInfo = {-1, 0};

#include "SmartData/Attribute.h"

template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() const throw()
{
    return this->value;
}

#include "AbilityGUIInfo.h"
#include "AbilityInstance.h"
#include "CCObject.h"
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
#include "Stub.h"
#include "TlkString.h"
#include <intrin.h>
#include <new>
#include <string>
#include <string.h>
#include <vector>
#include <windows.h>

extern ECBase::ECString g_emptyString;

void __cdecl ParseBoolFromWString(void *text, bool *out);

void __cdecl FormatBoolToWString(bool *value, void *out);

namespace SmartData
{
template <class T> void StringToValue(const ECBase::ECString &text, T *value);

template <class T> void ValueToString(const T *value, void *out);

void ConvertBoolFromString(void *string, unsigned char *out);

void ConvertBoolToString(const unsigned char *value, void *outString);

typedef Attribute<ECBase::ECString> ECStringAttribute;

bool operator==(const ECStringAttribute &a, const ECStringAttribute &b);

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

template __declspec(noinline) std::vector<FloatAttribute>::vector(const vector &);

template <>
__forceinline ECBase::ECDynArray<UnsignedAttribute>::ECDynArray(const ECDynArray &other)
    : std::vector<UnsignedAttribute>(other)
{
}

template <>
__forceinline ECBase::ECDynArray<FloatAttribute>::ECDynArray(const ECDynArray &other)
    : std::vector<FloatAttribute>(other)
{
}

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

class Alert;

class ArmyInfo;

class Backpack;

class CCCreature;

class CCCreatureStats;

class CCWayPoint;

class ChanterBoard;

class ChanterEntry;

class ClassRank;

class CodexEntry;

class CodexGroup;

class ConversationLine;

class ConversationRecord;

class EffectGUIInfo;

class HeroInfo;

class Inventory;

class ItemRepository;

class MapLocation;

class MapObject;

class MapTravelPoint;

class ModuleInfo;

class PartyMemberApproval;

class PlotGroup;

class PlotItems;

class PlotTip;

class PortraitProperties;

class PRCDownloadingContent;

class PRCInstalledContent;

class PRCOffer;

class Response;

class SaveFileInfo;

class Tutorial;

namespace GUI
{
class AppearanceSliderGroup;

template <class T> class AppearanceSlider;

class ChampionshipScoreboardEntry;

class GeneralScoreboardEntry;

class Ingredient;

class Recipe;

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

// From src/Data/0x005C5A60_SmartData_SmartObject_GetOwner.cpp
// FUNCTION: 0x005C5A60
void *SmartData::SmartObject::GetOwner()
{
    return this;
}

// From src/Data/0x005C5B30_SmartData_SmartObject_SmartObject.cpp
// FUNCTION: 0x005C5B30
SmartData::SmartObject::~SmartObject()
{
    unsigned int hash = TokenManager::Get()->FindKeyOfObject(this);
    if (hash != 0xffffffff)
    {
        TokenManager::Get()->ClearObject(hash);
    }
}

// VC8 emits this copy routine out of line for the named-member map.
typedef AttributeMembers::Base::_Mybase AttributeMemberHash;

// FUNCTION: 0x005C5C20
SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                     SmartData::NamedMemberLookup>::
    Attribute(const ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > &value)
    : InternalStorage<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > >(value)
{
}

// The member table's slots the exe shares with other identical functions (0x004137C0, 0x007268D0, 0x0083A430,
// 0x0096BDF0, 0x006EF100).
typedef SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup> AttributeTable;

// From src/Data/0x005C5CA0_SmartData_SmartObject_SmartObject.cpp
// FUNCTION: 0x005C5CA0
SmartData::SmartObject::SmartObject()
    : Attribute(ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >())
{
}

// From src/Data/0x005C5D60_SmartData_SmartObject_SmartObject.cpp
// Clone passes *this to the copy constructor, which initializes an empty
// Attribute.
// FUNCTION: 0x005C5D60
SmartData::SmartObject::SmartObject(const SmartObject &)
    : Attribute(ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >())
{
}
