#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// These headers expose different legacy receiver and observer declarations.
#define Messages ReceiverDeclarations
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#undef Messages
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#define Messages ObserverDeclarations
#define std ObserverContainers
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#undef std
#undef Messages

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {

class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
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
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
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
class GUIFadeToBlackLoading : public GUI::GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIFadeToBlackLoading();
    virtual void OnShow();
};
}

// FUNCTION: 0x00728190
GUI::GUIFadeToBlackLoading::~GUIFadeToBlackLoading()
{
}
