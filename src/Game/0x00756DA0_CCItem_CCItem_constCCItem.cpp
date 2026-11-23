// Isolate the ABI-only library declarations embedded in the two game headers
// from the complete VC library used by MessageObserver and ECString.
#include "CItem.h"
namespace GameABI { using std::wstring; }
// Reserve std::wstring for CItem's out-of-line ABI declaration. The STL
// typedef still denotes basic_string<wchar_t> throughout ECString.h.
#define wstring stl_wstring
namespace SmartData {
class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L=NoMemberLookup,class S=InternalStorage,class O=ObserverNotification> class Attribute;
}
#include "CGameObject.h"
#include <intrin.h>
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "ECBase/ECString.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#undef wstring
#include "EffectVectorStorage.h"
template<> std::vector<unsigned int>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
template<> std::vector<unsigned char>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned char>::_Tidy();

#define Stub EffectListStub
#define std GameABI
// Slot 15 is called CreateVisualForEffect in the area hierarchy, but the
// implementation in this vtable is CCObject::StartEffectVfx.
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#undef std
#undef Stub

extern unsigned char DAT_00B593FD;
class LocString { public: LocString(); int pad[2]; GameABI::wstring text; int unk24; };
class TlkString : public LocString {};
template<> __declspec(nothrow) void std::vector<SmartData::Attribute<unsigned int> >::_Tidy();
namespace ECBase { template<class T> class ECDynArray; template<class K,class V,class P> class ECHashMap {}; template<class T> class ECHashParams {}; }
namespace SmartData {
template<> Attribute<unsigned int>::Attribute(const unsigned int&) throw();

template<> Attribute<unsigned int>::~Attribute() throw();
extern template __declspec(noinline) Attribute<unsigned int>::Attribute(const Attribute<unsigned int>&);
struct IndexedMemberLookup {}; struct NamedMemberLookup {};
class ObserverNotification { public: virtual ~ObserverNotification(); int pad[13]; };
template<class L,class S,class O> class Attribute<int,L,S,O> { public: Attribute(const int&) throw(); Attribute(const Attribute&) throw(); ~Attribute() throw(); int pad[4]; };
template<class L,class S,class O> class Attribute<bool,L,S,O> { public: Attribute(const bool&) throw(); ~Attribute() throw(); int pad[4]; };
template<> class Attribute<TlkString> { public: Attribute(const LocString&); ~Attribute() throw(); int pad[13]; };
template<> class Attribute<ECBase::ECString> { public: Attribute(const GameABI::wstring&); ~Attribute() throw(); int pad[10]; };
}
struct ObjectIDArrayMemberLookup {};
namespace ECBase {
template<class T> class ECDynArray : public EffectVectorStorage<T> { public: ECDynArray(unsigned int n):EffectVectorStorage<T>(n) {} };
template<> class ECDynArray<SmartData::Attribute<int> > { public: ECDynArray(unsigned int); int pad[4]; ~ECDynArray() { ((EffectVectorStorage<SmartData::Attribute<unsigned int> >*)this)->_Tidy(); } };
}
namespace SmartData {
template<class T,class L,class S,class O> class Attribute<ECBase::ECDynArray<T>,L,S,O> { public: Attribute(const ECBase::ECDynArray<T>&); ~Attribute() throw(); int pad[7]; };
template<> class Attribute<ECBase::ECDynArray<unsigned int>,ObjectIDArrayMemberLookup> { public: Attribute(const std::vector<unsigned int>&); ~Attribute() throw(); int pad[7]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup> { public: virtual void* FindMember(unsigned int); virtual ~Attribute(); };
}
class CCObject : public CGameObject, public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup>, public SmartData::ObserverNotification, public SEffectsHolder {
public: CCObject(int type, int id); virtual ~CCObject();
virtual unsigned int Get(); virtual unsigned char GetObjectType(); virtual void RunEventScript(int); virtual void* GetObjectTimer();
virtual void GetDebugString(void*);
virtual void QueueEffectAnimation(CGameEffect*); virtual void PlayAnimation(unsigned int);
virtual int StartEffectVfx(void*); virtual int CreateVisual(int,int,int,int,int);
virtual void ApplyCameraShake(void*); virtual int GetModelLodLevel(); virtual int IsActive();
char unknown[0x440 - sizeof(CGameObject) - sizeof(Messages::MessageObserver) - 4 - sizeof(SmartData::ObserverNotification) - sizeof(SEffectsHolder)];
};
class CCItem : public CCObject, public CItem {
public: CCItem(int id,int baseItem); CCItem(const CCItem& other); virtual ~CCItem(); virtual void SetBaseItem(unsigned short); void InitDefaults(int);
virtual int RegisterClass(); virtual void RegisterMessageHandlers();
virtual void SaveToStruct(void*); virtual unsigned char LoadPlacementFromStruct(void*, int); virtual int ReadFields(void*, void*, void*);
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
// FUNCTION: 0x00756DA0
CCItem::CCItem(const CCItem& other) : CCObject(DAT_00B593FD,-1), CItem(other),
runeSlots(std::vector<unsigned int>(0)), runeSlotMask(0u), location(0),
baseItemId(0), materialType(0), materialProgression(0),
description(LocString()), sizeX(0), sizeY(0), icon(GameABI::wstring()),
equippableSlots(0u), cost(0), storeFlag(0u),
defaultAmmo(false), damaged(0), stackSize(other.stackSize), stackingGroupId(other.stackingGroupId),
unique(0), newlyAcquired(false), irremovable(false), indestructible(false), infiniteStock(false),
abilityId(0u), recipeId(0),
properties(ECBase::ECDynArray<SmartData::Attribute<int> >(0)), propertyPowers(ECBase::ECDynArray<SmartData::Attribute<int> >(0)),
propertyEffectIds(0), propertyVfxIds(0), dataTreeRegistered(false), reservations(0) {}
