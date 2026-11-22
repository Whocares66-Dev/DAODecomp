// These headers carry incompatible private declarations of their dependencies.
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"
namespace ObserverDeclarations {
#include "Messages/Observer.h"
}
#define Observer ObservableObserver
#define std ObservableStorage
#include "Messages/Observable.h"
#undef std
#undef Observer
namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class U, class V, class W> class Attribute {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};

class AttrPair : public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    virtual ~AttrPair();
};

class SmartObject : public Messages::MessageObserver, public AttrPair {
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
    virtual void* OnShow();
    virtual void* Close();
    virtual void* Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
};
}

namespace GUI {
class GUISkills : public GUI::GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUISkills();
    virtual void* OnShow();
    virtual void* Close();
};
}

// FUNCTION: 0x0072FB10
GUI::GUISkills::~GUISkills() {
}



