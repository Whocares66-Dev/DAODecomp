#include <windows.h>
#include "ResRef.h"  // verified class header (tools/adopt.py)

extern unsigned char DAT_00B59400;

class ItemRepository;
namespace ECBase { template<class K> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
template<class T> class vector {
public:
    vector(unsigned int n);
    ~vector();
    int pad[4];
};
}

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
class IAttribute { public: virtual void* FindMember(unsigned int); virtual ~IAttribute(); };
class NamedMemberLookup {};
class IndexedPointerMemberLookup {};

template<class T> struct AttrSize { enum { value = 0x34 }; };
template<> struct AttrSize<bool> { enum { value = 0x10 }; };
template<> struct AttrSize<ItemRepository*> { enum { value = 0x10 }; };

template<class T, class L, class S, class O>
class Attribute {
public:
    Attribute(const T& v) throw();
    Attribute(const LocString& v);
    ~Attribute();
    char pad[AttrSize<T>::value];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int>>, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
};

}

typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;
typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrTlk;
typedef SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrItem;

class CGameObject {
public:
    virtual ~CGameObject();
    int pad[5];
};

namespace Messages {
class MessageReceiver {
public:
    virtual ~MessageReceiver();
    int pad;
};
class Observer {
public:
    virtual void OnNotify(void*);
    virtual void OnNotifierDestroyed(void*);
    virtual ~Observer();
    int pad[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void*);
};
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int>>, NamedMemberLookup, InternalStorage, ObserverNotification> {};
}

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
};

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    CCObject(int a, int b);
    char pad[0x440 - 0x74];
};

class ItemPossessor {
public:
    ItemPossessor();
    virtual ~ItemPossessor();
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





