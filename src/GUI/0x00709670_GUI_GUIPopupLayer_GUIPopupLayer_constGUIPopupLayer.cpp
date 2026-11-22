#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
// Keep the observer header's legacy vector separate from the standard containers.
#define vector ObserverVector
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#undef vector
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Windows API macros must not rename the receiver overrides.
#undef GetClassInfo
#undef RegisterClass
namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}

namespace SmartData {

class NamedMemberLookup {};
class NoMemberLookup {};
class ObjectIDMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const void* src);
    ~Attribute();
    char pad[sizeof(T) > 8 ? 0x28 : 0x10];
};

template<class L, class S, class N>
class Attribute<int, L, S, N> {
public:
    Attribute(const void* src) throw();
    ~Attribute();
    char pad[0x10];
};

template<class L, class S, class N>
class Attribute<unsigned int, L, S, N> {
public:
    Attribute(const void* src) throw();
    char pad[0x10];
};
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};

}

namespace SmartDataStub {
class AttrA {
public:
    virtual ~AttrA();
};
class AttrB {
public:
    virtual ~AttrB();
};
}

namespace GUI {
class GUIScene : public Messages::MessageReceiver, public Messages::Observer, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public SmartDataStub::AttrB {
public:
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotify(void* attribute);
    virtual ~GUIScene();
    char pad[0xc0 - 0x24];
};

class GUIPopupLayer : public GUIScene {
public:
    GUIPopupLayer(const GUIPopupLayer& other);
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIPopupLayer();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0c0;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0e8;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0f8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a108;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a130;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a140;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a150;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a178;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1a0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1c8;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1f0;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a200;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a210;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a238;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a260;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a288;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a2b0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a2d8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a300;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a328;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a350;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a360;
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a370;
};
}

// FUNCTION: 0x00709670
GUI::GUIPopupLayer::GUIPopupLayer(const GUIPopupLayer& other)
    : GUI::GUIScene(other),
      a0c0(&other.a0c0),
      a0e8(&other.a0e8),
      a0f8(&other.a0f8),
      a108(&other.a108),
      a130(&other.a130),
      a140(&other.a140),
      a150(&other.a150),
      a178(&other.a178),
      a1a0(&other.a1a0),
      a1c8(&other.a1c8),
      a1f0(&other.a1f0),
      a200(&other.a200),
      a210(&other.a210),
      a238(&other.a238),
      a260(&other.a260),
      a288(&other.a288),
      a2b0(&other.a2b0),
      a2d8(&other.a2d8),
      a300(&other.a300),
      a328(&other.a328),
      a350(&other.a350),
      a360(&other.a360),
      a370(&other.a370)
{
}

