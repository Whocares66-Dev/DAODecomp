#include "CGameObject.h"
#include "ItemPossessor.h"
#include "Messages/IObservable.h"  // verified class header (tools/adopt.py)
#undef RegisterClass



extern unsigned char DAT_00B59405;
namespace SmartData { class NoMemberLookup; class InternalStorage; class ObserverNotification; class IndexedMemberLookup; class IndexedPointerMemberLookup; }
class ObjectIDMemberLookup; class ObjectIDArrayMemberLookup;
class CCCreature; class PartyPickerEntry; class PartyMemberApproval; class PartyMemberRecord;
namespace std { template<class T> struct vector; }
namespace ECBase { template<class T> class ECDynArray; }
namespace std {
#define VECTOR_TYPE(T) template<> struct vector<T> { explicit vector(unsigned int); void _Tidy() throw(); ~vector() throw() { ((vector<void*>*)this)->_Tidy(); } int pad[4]; };
template<> struct vector<void*> { explicit vector(unsigned int); void _Tidy() throw(); ~vector() throw() { _Tidy(); } int pad[4]; };
VECTOR_TYPE(unsigned int)
VECTOR_TYPE(CCCreature*)
VECTOR_TYPE(PartyPickerEntry*)
VECTOR_TYPE(PartyMemberApproval*)
VECTOR_TYPE(PartyMemberRecord*)
#undef VECTOR_TYPE
}
namespace ECBase {
#define ARRAY_TYPE(T) template<> class ECDynArray<T> : public std::vector<T> { public: explicit ECDynArray(unsigned int n) : std::vector<T>(n) {} };
ARRAY_TYPE(unsigned int)
ARRAY_TYPE(CCCreature*)
ARRAY_TYPE(PartyPickerEntry*)
ARRAY_TYPE(PartyMemberApproval*)
ARRAY_TYPE(PartyMemberRecord*)
#undef ARRAY_TYPE
}
namespace std {
template<class T> class _Tree { public: struct Node { Node *left,*parent,*right; int pad[4]; unsigned char color, isnil; }; Node* _Buynode(); int unk0; Node* head; int size; int unkC; };
template<class T> class set { public: set(unsigned); ~set(); int pad[4]; };
class wstring { public: wstring(); ~wstring(); int pad[7]; };
}
namespace Messages {
class MessageReceiver { public: MessageReceiver(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int pad[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); virtual ~MessageObserver(); };

class Observable : public IObservable { public: virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); };
}
namespace ECBase { template<class K> struct ECHashParams {}; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class IAttribute { public: virtual void* FindMember(unsigned int); virtual ~IAttribute(); virtual int HasMember(unsigned int); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual unsigned int GetMemberId(void*); virtual void* GetMemberName(unsigned int); virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*); virtual int GetMemberCount(); virtual void* CreateMemberIterator(); virtual void vf48(); virtual void* GetOwner(); virtual void RefreshData(); };
class NamedMemberLookup;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public: virtual void* FindMember(unsigned int); virtual ~Attribute(); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int); virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*); virtual int GetMemberCount(); virtual void* CreateMemberIterator(); virtual void vf48(); virtual void* GetOwner(); virtual void RefreshData(); int pad[12]; };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: SmartObject(); virtual ~SmartObject(); virtual void* Clone(); virtual void OnNotify(void*); virtual void* RegisterClass(); int unk54; };
}
// Explicit specializations reflect the different storage sizes and argument types.
namespace SmartData {
template<> class Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const bool&) throw(); ~Attribute(); int pad[4]; };
template<> class Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const int&) throw(); ~Attribute(); int pad[4]; };
template<> class Attribute<float,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const float&) throw(); ~Attribute(); int pad[4]; };
template<> class Attribute<unsigned int,ObjectIDMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const unsigned int&) throw(); ~Attribute(); int pad[4]; };
}
typedef SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> BoolAttr;
typedef SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> IntAttr;
typedef SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> FloatAttr;
template<> SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute(const unsigned int&) throw();
typedef SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> UIntAttr;
typedef SmartData::Attribute<unsigned int,ObjectIDMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> IdAttr;
namespace std { template<> struct vector<UIntAttr> { void _Tidy() throw(); }; }
namespace ECBase {
template<> class ECDynArray<BoolAttr> { public: explicit ECDynArray(unsigned int); ~ECDynArray() { ((std::vector<UIntAttr>*)this)->_Tidy(); } int pad[4]; };
}
namespace SmartData {
template<> class Attribute<ECBase::ECDynArray<unsigned int>,ObjectIDArrayMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const std::vector<unsigned int>&); ~Attribute(); int pad[7]; };
template<> class Attribute<ECBase::ECDynArray<BoolAttr>,IndexedMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const ECBase::ECDynArray<BoolAttr>&); ~Attribute(); int pad[7]; };
template<class T> class Attribute<ECBase::ECDynArray<T*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const std::vector<T*>&); ~Attribute(); int pad[7]; };
}
typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>,ObjectIDArrayMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> IdArrayAttr;
typedef SmartData::Attribute<ECBase::ECDynArray<BoolAttr>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> BoolArrayAttr;
template<class T> class Dummy;
struct FollowerInfo { int state, substate; bool locked, unk; FollowerInfo() : state(0),substate(0),locked(false),unk(true) {} };
namespace std { template<class A,class B> struct pair {}; template<class T> class allocator { public: allocator() {} }; }
namespace ECMemory {
void operator_delete(void* p);
}

struct Elem36;

namespace std {
template <class T>
struct list {
    void* unk0;
    void* head;
    int size;
    void* _Buyheadnode();
    void clear();
    list() {
        head = _Buyheadnode();
        size = 0;
    }
    ~list();
};
}

namespace EC {
namespace Cutscene {
struct ListCursor {
    void* list;
    void* node;
};

__forceinline ListCursor MakeCursor(std::list<Elem36>* l) {
    ListCursor r;
    r.node = l->head;
    r.list = l;
    return r;
}

struct Member10 {
    int pad[4];
    void FUN_006AFE40(int n, ListCursor* p);
};

}}
namespace stdext { template<class K> class hash_compare { public: hash_compare() {} }; template<class K,class V> class hash_map { public: hash_map(const hash_compare<K>&,const std::allocator<std::pair<const K,V> >&); ~hash_map(); int unk0; std::list<Elem36> unk4; EC::Cutscene::Member10 unk10; int unk20, unk24; }; }
template<class K,class V> stdext::hash_map<K,V>::hash_map(const stdext::hash_compare<K>&,const std::allocator<std::pair<const K,V> >&) {
 EC::Cutscene::ListCursor c = EC::Cutscene::MakeCursor(&unk4);
 unk10.FUN_006AFE40(9,&c); unk20 = 1; unk24 = 1;
}
namespace ECBase { template<class K,class V,class P = ECHashParams<K> > class ECHashMap { public: ECHashMap(const K& key = K(), const V& value = V()) : map(stdext::hash_compare<K>(),std::allocator<std::pair<const K,V> >()), defaultKey(key), defaultValue(value) {} ~ECHashMap(); stdext::hash_map<K,V> map; K defaultKey; V defaultValue; }; }
class Notifications { public: Notifications(); ~Notifications(); int pad[0xe4/4]; };
struct PartyStoredItem { int ownerId,slot,set; };
template<class K,class V> class Map { public: Map() { map.head = map._Buynode(); map.head->isnil = 1; map.head->parent = map.head; map.head->left = map.head; map.head->right = map.head; defaultValue.ownerId = 0; defaultValue.slot = 0; map.size = 0; defaultValue.set = 0; } ~Map(); std::_Tree<int> map; V defaultValue; };
class CCParty : public CGameObject, public SmartData::SmartObject, public ItemPossessor {
public:
 CCParty(void*); virtual ~CCParty(); virtual void* RegisterClass(); virtual void SendInventoryFullTelemetry(bool*); virtual void OnItemAdded(void*); virtual void OnItemRemoved(void*); virtual void* FindItemByTag(void*); virtual int unk14(); virtual ItemLocation* GetItemLocation();
 UIntAttr partyPickerGuiStatus; BoolAttr autoLevelDefault, quickbarLocked, holdPositions; FloatAttr quickbarExpandValue; int unkC4;
 IdArrayAttr members; BoolArrayAttr memberSelected; IdArrayAttr summons; BoolArrayAttr summonSelected; IdArrayAttr unk138;
 IntAttr selectableMemberCount,selectedCount; IdAttr selectedChar; std::vector<unsigned int> selectedIds;
 SmartData::Attribute<ECBase::ECDynArray<CCCreature*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> selectedCreatures;
 UIntAttr maxMembers; IntAttr survivalSkill; BoolAttr capturedOnDeath; int unk1e0,unk1e4; IdAttr leader,hero; int unk208[3];
 std::vector<PartyMemberRecord*> memberRecords; int unk224[4]; std::vector<unsigned int> activePartyIds; IdArrayAttr poolMembers;
 std::vector<unsigned int> nonPartyFollowerIds; SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> partyPickerList; IdArrayAttr trackedCreatures;
 ECBase::ECHashMap<unsigned int,FollowerInfo> followerStates; BoolAttr inCamp; std::vector<unsigned int> seenLines;
 SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> approval;
 int unk31c; float unk320,unk324,unk328; int unk32c; Notifications notifications; int unk414; std::set<int> survivalSet; int unk42c[3]; Map<unsigned int,PartyStoredItem> storedItems; int unk450; std::wstring firstName,lastName,dogName;
};
// FUNCTION: 0x006398B0
CCParty::CCParty(void* arg) : CGameObject(DAT_00B59405,0xffffffff),
 partyPickerGuiStatus(0), autoLevelDefault(false),quickbarLocked(false),holdPositions(false),quickbarExpandValue(0.0f),
 members(std::vector<unsigned int>(0)), memberSelected(ECBase::ECDynArray<BoolAttr>(0)), summons(std::vector<unsigned int>(0)), summonSelected(ECBase::ECDynArray<BoolAttr>(0)), unk138(std::vector<unsigned int>(0)),
 selectableMemberCount(0),selectedCount(0),selectedChar(0),selectedIds(0),selectedCreatures(std::vector<CCCreature*>(0)),maxMembers(0),survivalSkill(0),capturedOnDeath(false),leader(0),hero(0),memberRecords(0),activePartyIds(0),poolMembers(std::vector<unsigned int>(0)),nonPartyFollowerIds(0),partyPickerList(std::vector<PartyPickerEntry*>(0)),trackedCreatures(std::vector<unsigned int>(0)),inCamp(false),seenLines(0),approval(std::vector<PartyMemberApproval*>(0)),unk320(0.0),unk324(0.0),unk328(0.0),survivalSet(0)
{}





