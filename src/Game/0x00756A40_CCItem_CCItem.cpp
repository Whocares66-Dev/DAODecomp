extern unsigned char DAT_00B593FD;
namespace std {
class wstring { public: wstring(); ~wstring(); char pad[28]; };
template<class T> class vector { public: vector(unsigned int n); void _Tidy() throw(); ~vector() { _Tidy(); } int pad[4]; };
template<> class vector<void*> { public: vector(unsigned int n); void _Tidy() throw(); ~vector() { _Tidy(); } int pad[4]; };
}
class LocString { public: LocString(); int pad[2]; std::wstring text; int unk24; };
class TlkString : public LocString {};
namespace ECBase { class ECString : public std::wstring {}; template<class T> class ECDynArray; template<class K,class V,class P> class ECHashMap {}; template<class T> class ECHashParams {}; }
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct IndexedMemberLookup {}; struct NamedMemberLookup {};
class ObserverNotification { public: virtual ~ObserverNotification(); int pad[13]; };
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
template<class T,class L=NoMemberLookup,class S=InternalStorage,class O=ObserverNotification> class Attribute { public: Attribute(const T&) throw(); ~Attribute() throw(); int pad[4]; };
template<> class Attribute<TlkString> { public: Attribute(const LocString&); ~Attribute() throw(); int pad[13]; };
template<> class Attribute<ECBase::ECString> { public: Attribute(const std::wstring&); ~Attribute() throw(); int pad[10]; };
}
struct ObjectIDArrayMemberLookup {};
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> { public: ECDynArray(unsigned int n):std::vector<T>(n) {} };
template<> class ECDynArray<unsigned int> { public: ECDynArray(unsigned int n) { ((std::vector<unsigned int>*)this)->std::vector<unsigned int>::vector(n); } ~ECDynArray() { ((std::vector<void*>*)this)->_Tidy(); } int pad[4]; };
template<> class ECDynArray<SmartData::Attribute<int> > { public: ECDynArray(unsigned int); int pad[4]; ~ECDynArray() { ((std::vector<SmartData::Attribute<unsigned int> >*)this)->_Tidy(); } };
}
namespace SmartData {
template<class T,class L,class S,class O> class Attribute<ECBase::ECDynArray<T>,L,S,O> { public: Attribute(const ECBase::ECDynArray<T>&); ~Attribute() throw(); int pad[7]; };
template<> class Attribute<ECBase::ECDynArray<unsigned int>,ObjectIDArrayMemberLookup> { public: Attribute(const std::vector<unsigned int>&); ~Attribute() throw(); int pad[7]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup> { public: virtual void FindMember(); virtual ~Attribute(); };
class SmartObject { public: virtual void GetClassInfo(); virtual ~SmartObject(); int pad[1]; };
}
namespace Messages { class MessageObserver { public: virtual void OnNotify(); virtual ~MessageObserver(); int pad[4]; }; }
class CGameObject { public: virtual ~CGameObject(); int pad[5]; };
class SEffectsHolder { public: virtual ~SEffectsHolder(); int pad[243]; };
class CCObject : public CGameObject, public SmartData::SmartObject, public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup>, public SmartData::ObserverNotification, public SEffectsHolder {
public: CCObject(int type, int id); virtual ~CCObject();
};
class CItem { public: CItem(); virtual ~CItem(); virtual void SetBaseItem(int); int pad[25]; };
class ItemLocation;
class CCItem : public CCObject, public CItem {
public: CCItem(int id,int baseItem); virtual ~CCItem(); virtual void SetBaseItem(int); void InitDefaults(int);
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
icon(std::wstring()),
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

