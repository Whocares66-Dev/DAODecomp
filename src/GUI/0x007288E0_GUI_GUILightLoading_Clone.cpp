#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// These legacy headers contain alternative, incompatible declarations of the
// bases also supplied by MessageObserver.h. Keep those versions separate.
namespace LegacyMessageReceiverHeader {
#include "Messages/MessageReceiver.h"
}
namespace LegacyObserverHeader {
#include "Messages/Observer.h"
}
#include "Messages/MessageObserver.h"

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
 class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
class AttrA {
public:
    virtual void* FindMember();
    virtual ~AttrA();
};
class AttrB {
public:
    virtual ~AttrB();
};
template<class Map, class Lookup, class Storage, class Notify> class Attribute : public AttrA, public AttrB {
public:
    virtual ~Attribute();
    virtual void* FindMember();
};
class SmartObject : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int>>, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    int pad[4];
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
};
}

namespace GUI {
class GUILightLoading : public GUI::GUIScene {
public:
    GUILightLoading(const GUILightLoading& other) : GUIScene(other) {}
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUILightLoading();
    int pad[(0xc0 - sizeof(GUIScene)) / 4];
};
}

// FUNCTION: 0x007288E0
void* GUI::GUILightLoading::Clone()
{
    return new GUILightLoading(*this);
}
