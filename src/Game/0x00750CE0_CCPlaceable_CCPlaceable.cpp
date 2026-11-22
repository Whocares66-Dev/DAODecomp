#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "ItemPossessor.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include "ResRef.h"
#include "CGameObject.h"
// Keep the header-local vector models distinct from the CRT vector.
#define vector ObserverVector
#define Observer StandaloneObserver
#include "Messages/Observer.h"
#undef Observer
#undef vector
#define vector EffectVector
#define Stub EffectListAccess
// Slot 15 is named for the CCArea override in the shared header.
// CCObject's implementation of this same slot is called StartEffectVfx.
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#undef Stub
#undef vector
#undef RegisterClass
// MessageObserver carries its own ABI views of the two message bases.
#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"
#undef MessageReceiver
#include "Messages/MessageObserver.h"
#define Stub AttributeAccess
// The shared interface marks these two methods pure, but the placeable
// inherits their IAttribute implementations (00407230 and 00406000).
// Retain the header signatures and slots; bind the two '= 0' initializers
// to static constants so this TU emits the inherited entries, not _purecall.
#define HasMember(params) HasMember(params); static const int hasMemberDefault
#define GetMemberId(params) GetMemberId(params); static const int memberIdDefault
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#undef Stub

// These container operations are out of line in the game binary.
namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
template<> vector<int>::vector(size_type count);
template<> vector<int>::~vector();
}

extern unsigned char DAT_00B59400;

class ItemRepository;
namespace ECBase { template<class K> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }

class LocString {
public:
    int pad0[2];
    std::wstring text;
    int pad1;
    LocString();
    ~LocString() {}
};

class TlkString {};

template<class T> class FixedArray {
public:
    FixedArray(unsigned int count);
    ~FixedArray();
    int pad[2];
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification { public: virtual ~ObserverNotification(); int pad[13]; };
class NamedMemberLookup {};
class IndexedPointerMemberLookup {};

// These attribute specializations have distinct storage from the unsigned-id attribute.
template<> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const bool& v) throw();
    ~Attribute();
    char pad[0x10];
};
template<> class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const LocString& v);
    ~Attribute();
    char pad[0x34];
};
template<> class Attribute<ItemRepository*, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(ItemRepository* const& v) throw();
    ~Attribute();
    char pad[0x10];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual void* CreateMemberIterator();
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
};
}

typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;
typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrTlk;
typedef SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrItem;

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {};
}

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    CCObject(int a, int b);
    virtual unsigned char LoadPlacementFromStruct(void*, int);
    virtual void GetDebugString(void*);
    virtual void QueueEffectAnimation(CGameEffect*);
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int);
    virtual void* GetObjectTimer();
    virtual void PlayAnimation(unsigned int);
    virtual int StartEffectVfx(void* effect);
    virtual int CreateVisual(int, int, int, int, int);
    virtual void ApplyCameraShake(void*);
    virtual int GetModelLodLevel();
    virtual int IsActive();
    char pad[0x440 - sizeof(CGameObject) - sizeof(SmartData::SmartObject) - sizeof(SEffectsHolder)];
};

namespace Stub {
class ClearDword_0x0 {
public:
    ClearDword_0x0();
    ~ClearDword_0x0();
    int v;
};
}

class CCPlaceable : public CCObject, public ItemPossessor {
public:
    CCPlaceable(int id);
    virtual void SaveToStruct(void*);
    virtual int ReadFields(void*, void*, void*);
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void* FindItemByTag(void*);
    virtual int unk14();
    virtual ItemLocation* GetItemLocation();
    virtual void OnItemAdded(void*);
    virtual void OnItemRemoved(void*);
    AttrBool isPlaceable;
    AttrTlk placeableName;
    AttrTlk primaryAction;
    AttrTlk secondaryAction;
    unsigned short appearance;
    ResRef artMode;
    ResRef field533;
    std::wstring keyName;
    LocString locString590;
    LocString locPopupText;
    char pad5e0[0x678 - 0x5e0];
    AttrItem inventory;
    char pad688[0x690 - 0x688];
    FixedArray<unsigned int> walkPatches;
    std::vector<int> positionList;
    char pad6a8[0x6b8 - 0x6a8];
    Stub::ClearDword_0x0 field6b8;
    char pad6bc[0x6d4 - 0x6bc];
    unsigned char loadFinished;
    void InitFields();
};

// FUNCTION: 0x00750CE0
CCPlaceable::CCPlaceable(int id)
    : CCObject((int)DAT_00B59400, id), ItemPossessor(),
      isPlaceable(true),
      placeableName(LocString()),
      primaryAction(LocString()),
      secondaryAction(LocString()),
      inventory((ItemRepository*)0),
      walkPatches(0),
      positionList(0)
{
    loadFinished = 0;
    InitFields();
}
