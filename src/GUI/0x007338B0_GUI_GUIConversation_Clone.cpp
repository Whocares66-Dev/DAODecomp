#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// The recovered headers embed incompatible versions of their dependencies.
// Keep the independent receiver and observer declarations in separate namespaces.
#define Messages ReceiverDeclarations
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#undef Messages
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#define Messages ObserverDeclarations
#define std ObserverContainers
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#undef std
#undef Messages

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
class GUIConversation : public GUI::GUIScene {
public:
    GUIConversation(const GUIConversation& other) : GUIScene(other) {}
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIConversation();
    virtual void OnShow();
    int pad[(0xc0 - sizeof(GUIScene)) / 4];
};
}

// FUNCTION: 0x007338B0
void* GUI::GUIConversation::Clone()
{
    return new GUIConversation(*this);
}
