// The named-member vtable inherits these two IAttribute implementations.
#define HasMember(args) HasMember(args); static const int HasMemberPureMarker
#define GetMemberId(args) GetMemberId(args); static const int GetMemberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef GetClassInfo
#undef RegisterClass

// MessageObserver supplies its own receiver declaration for this hierarchy.
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
class GUIISOEntry;

namespace ECBase {
template <class T> class ECDynArray;

template <class K, class V, class P> class ECHashMap {};
template <class K> class ECHashParams {};
}

namespace SmartData {
class NoMemberLookup {};
class NamedMemberLookup {};
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class Observable;

class Observable {
public:
    virtual ~Observable();
    int pad[2];
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Observable {
public:
    Attribute(const void* other);
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    ~Attribute();
};

template <>
class Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const void* other) throw();
    ~Attribute();
    int pad[4];
};

template <>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const void* other) throw();
    ~Attribute();
    int pad[4];
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    int pad[(0xc0 - 0x2c) / 4];
};

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrString;
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;
typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrDyn;

class GUILogin : public GUIScene {
public:
    GUILogin(const GUILogin& other);
    virtual ~GUILogin();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();

    AttrString s0c0;
    int p0[0x18 / 4];
    AttrString sE8;
    int p1[0x18 / 4];
    AttrString s110;
    int p2[0x18 / 4];
    AttrString s138;
    int p3[0x18 / 4];
    AttrString s160;
    int p4[0x18 / 4];
    AttrInt i188;
    AttrInt i198;
    AttrInt i1a8;
    AttrString s1b8;
    int p5[0x18 / 4];
    AttrInt i1e0;
    AttrInt i1f0;
    AttrInt i200;
    AttrBool b210;
    AttrBool b220;
    AttrString s230;
    int p6[0x18 / 4];
    AttrBool b258;
    AttrBool b268;
    AttrBool b278;
    AttrBool b288;
    AttrInt i298;
    AttrDyn d2a8;
    int p7[0x0c / 4];
    AttrDyn d2c4;
    int p8[0x0c / 4];
    AttrString s2e0;
    int p9[(0x308 - 0x2f0) / 4];
    bool flag308;
    bool flag309;
    unsigned char flag30a;
};
}

// FUNCTION: 0x0061CBE0
GUI::GUILogin::GUILogin(const GUILogin& other)
    : GUIScene(other),
      s0c0(&other.s0c0),
      sE8(&other.sE8),
      s110(&other.s110),
      s138(&other.s138),
      s160(&other.s160),
      i188(&other.i188),
      i198(&other.i198),
      i1a8(&other.i1a8),
      s1b8(&other.s1b8),
      i1e0(&other.i1e0),
      i1f0(&other.i1f0),
      i200(&other.i200),
      b210(&other.b210),
      b220(&other.b220),
      s230(&other.s230),
      b258(&other.b258),
      b268(&other.b268),
      b278(&other.b278),
      b288(&other.b288),
      i298(&other.i298),
      d2a8(&other.d2a8),
      d2c4(&other.d2c4),
      s2e0(&other.s2e0) {
    flag308 = other.flag308;
    flag309 = other.flag309;
    flag30a = other.flag30a;
}



