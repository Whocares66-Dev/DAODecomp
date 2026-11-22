#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// These legacy headers also declare the bases supplied by MessageObserver.h.
// Keep their incompatible declarations in separate scopes.
namespace MessageReceiverHeader {
#include "Messages/MessageReceiver.h"
}
namespace ObserverHeader {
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
class GUIChanters : public GUI::GUIScene {
public:
    GUIChanters(const GUIChanters& other) : GUIScene(other) {}
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIChanters();
    int pad[(0xc0 - sizeof(GUIScene)) / 4];
};
}

// FUNCTION: 0x0072DE00
void* GUI::GUIChanters::Clone()
{
    return new GUIChanters(*this);
}
