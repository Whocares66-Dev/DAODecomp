// The older dependency headers carry small standard-library declarations.
// Keep those declarations separate from the complete STL used by ECString.
#include <windows.h>
#undef GetClassInfo
#undef RegisterClass
#define wstring LibraryWstring
#include "ECBase/ECString.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#undef wstring
#define CITEM_EXTERNAL_TYPES
// Private copies of the string and location types this unit was written against (it still carries private CCObject/CCItem).
namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
wstring(const wstring& other);
};
}
class ItemLocation {
public:
    int index;
    int group;
    int slot;
    int set;
    int field4;
    int field5;
    static ItemLocation s_invalidLocation;
};
typedef ItemLocation CItemLocationKey;
typedef std::wstring CItemString;
#include "CItem.h"
#define _interlockedbittestandset _intrin_interlockedbittestandset
#define _interlockedbittestandreset _intrin_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#define Stub EffectListStub
#include "SEffectsHolder.h"
#undef Stub
#include "EffectVectorStorage.h"
template<> std::vector<unsigned int>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
template<> std::vector<unsigned char>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned char>::_Tidy();

#define ItemWstring wstring
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct IndexedMemberLookup {}; struct NamedMemberLookup {};
class ObserverNotification { public: virtual ~ObserverNotification(); int pad[13]; };
template<class T,class L=NoMemberLookup,class S=InternalStorage,class O=ObserverNotification> class Attribute;
}
#include "CGameObject.h"
namespace SmartData {
template<> Attribute<unsigned int>::Attribute(const unsigned int&) throw();
template<> Attribute<unsigned int>::~Attribute() throw();
}
extern unsigned char DAT_00B593FD;
class LocString { public: LocString(); int pad[2]; std::ItemWstring text; int unk24; };
class TlkString : public LocString {};
template<> __declspec(nothrow) void std::vector<SmartData::Attribute<unsigned int> >::_Tidy();
namespace ECBase { template<class T> class ECDynArray; template<class K,class V,class P> class ECHashMap {}; template<class T> class ECHashParams {}; }
namespace SmartData {
template<> class Attribute<int> { public: Attribute(const int&) throw(); ~Attribute() throw(); int pad[4]; };
template<> class Attribute<bool> { public: Attribute(const bool&) throw(); ~Attribute() throw(); int pad[4]; };
template<> class Attribute<TlkString> { public: Attribute(const LocString&); ~Attribute() throw(); int pad[13]; };
template<> class Attribute<ECBase::ECString> { public: Attribute(const std::ItemWstring&); ~Attribute() throw(); int pad[10]; };
}
struct ObjectIDArrayMemberLookup {};
namespace ECBase {
template<class T> class ECDynArray : public EffectVectorStorage<T> { public: ECDynArray(unsigned int n):EffectVectorStorage<T>(n) {} };
template<> class ECDynArray<unsigned int> { public: ECDynArray(unsigned int); ~ECDynArray() { ((EffectVectorStorage<void*>*)this)->_Tidy(); } int pad[4]; };
template<> class ECDynArray<SmartData::Attribute<int> > { public: ECDynArray(unsigned int); int pad[4]; ~ECDynArray() { ((EffectVectorStorage<SmartData::Attribute<unsigned int> >*)this)->_Tidy(); } };
}
namespace SmartData {
template<class T,class L,class S,class O> class Attribute<ECBase::ECDynArray<T>,L,S,O> { public: Attribute(const ECBase::ECDynArray<T>&); ~Attribute() throw(); int pad[7]; };
template<> class Attribute<ECBase::ECDynArray<unsigned int>,ObjectIDArrayMemberLookup> { public: Attribute(const std::vector<unsigned int>&); ~Attribute() throw(); int pad[7]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup> { public: virtual void* FindMember(unsigned int); virtual ~Attribute(); };
class SmartObject : public Messages::MessageObserver {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual ~SmartObject();
};
}
class CCObject : public CGameObject, public SmartData::SmartObject, public SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup>, public SmartData::ObserverNotification, public SEffectsHolder {
public: CCObject(int type, int id); virtual ~CCObject();
virtual void GetDebugString(void*);
virtual void QueueEffectAnimation(CGameEffect*);
virtual void PlayAnimation(unsigned int);
virtual int CreateVisualForEffect(void*);
virtual int CreateVisual(int, int, int, int, int);
virtual void ApplyCameraShake(void*);
virtual int GetModelLodLevel();
virtual int IsActive();
virtual unsigned int Get(); virtual unsigned char GetObjectType(); virtual void RunEventScript(int); virtual void* GetObjectTimer();
char effectsData[0x3D0 - sizeof(SEffectsHolder)];
};
class CCItem : public CCObject, public CItem {
public: CCItem(int id,int baseItem); virtual ~CCItem(); virtual void SetBaseItem(unsigned short); void InitDefaults(int);
virtual int RegisterClass();
virtual void RegisterMessageHandlers();
virtual void SaveToStruct(void*);
virtual unsigned char LoadPlacementFromStruct(void*, int);
virtual int ReadFields(void*, void*, void*);
int pad4A8[5];
SmartData::Attribute<ECBase::ECDynArray<unsigned int>,ObjectIDArrayMemberLookup> runeSlots;
SmartData::Attribute<unsigned int> runeSlotMask;
ItemLocation* location;
SmartData::Attribute<int> baseItemId;
SmartData::Attribute<int> materialType;
SmartData::Attribute<int> materialProgression;
SmartData::Attribute<TlkString> description;
SmartData::Attribute<int> sizeX;
SmartData::Attribute<int> sizeY;
SmartData::Attribute<ECBase::ECString> icon;
SmartData::Attribute<unsigned int> equippableSlots;
SmartData::Attribute<int> cost;
int baseCost; int invSubgroup;
SmartData::Attribute<unsigned int> storeFlag;
SmartData::Attribute<bool> defaultAmmo;
SmartData::Attribute<int> damaged;
SmartData::Attribute<int> stackSize;
SmartData::Attribute<unsigned int> stackingGroupId;
SmartData::Attribute<int> unique;
SmartData::Attribute<bool> newlyAcquired;
SmartData::Attribute<bool> irremovable;
SmartData::Attribute<bool> indestructible;
SmartData::Attribute<bool> infiniteStock;
SmartData::Attribute<unsigned int> abilityId;
SmartData::Attribute<int> recipeId;
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >,SmartData::IndexedMemberLookup> properties, propertyPowers;
std::vector<unsigned char> propertyEffectIds, propertyVfxIds;
int currentVfxPropertyId; unsigned int currentVfxPower; int baseItemType; int showMaterial;
bool dataTreeRegistered;
std::vector<unsigned int> reservations;
};
// FUNCTION: 0x00756A40
CCItem::CCItem(int id, int baseItem) : CCObject(DAT_00B593FD,id), CItem(),
runeSlots(std::vector<unsigned int>(0)), runeSlotMask((unsigned int&)(id=0)), location(0),
baseItemId((int&)(id=0)),
materialType((int&)(id=0)),
materialProgression((int&)(id=0)),
description(LocString()),
sizeX((int&)(id=0)),
sizeY((int&)(id=0)),
icon(std::ItemWstring()),
equippableSlots((unsigned int&)(id=0)),
cost((int&)(id=0)),
storeFlag((unsigned int&)(id=0)),
defaultAmmo((*(bool*)&id = false)),
damaged((int&)(id=0)),
stackSize((int&)(id=1)),
stackingGroupId((unsigned int&)(id=0)),
unique((int&)(id=0)),
newlyAcquired((*(bool*)&id = false)),
irremovable((*(bool*)&id = false)),
indestructible((*(bool*)&id = false)),
infiniteStock((*(bool*)&id = false)),
abilityId((unsigned int&)(id=200000)),
recipeId((int&)(id=0)),
properties(ECBase::ECDynArray<SmartData::Attribute<int> >(0)),
propertyPowers(ECBase::ECDynArray<SmartData::Attribute<int> >(0)),
propertyEffectIds(0),propertyVfxIds(0),dataTreeRegistered(false),reservations(0)
{ InitDefaults(baseItem); }
