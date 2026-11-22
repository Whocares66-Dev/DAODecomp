// Candidate for 0x0072EB40 GUI::GUIOptions::~GUIOptions.

#include "SmartData/IAttribute.h"
#include "Messages/MessageObserver.h"

// MessageObserver supplies the receiver and observer definitions for this
// hierarchy. Isolate the conflicting standalone header views so the actual
// bases (and their inherited virtual methods) retain their linkage names.
namespace ReceiverHeaderView {
#include "Messages/MessageReceiver.h"
}
namespace ObserverHeaderView {
#include "Messages/Observer.h"
}

#define Observer ObservableObserverView
#define vector ObservableVectorView
#include "Messages/Observable.h"
#undef vector
#undef Observer

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {

class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class A, class B, class C, class D> class Attribute {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>, public Messages::Observable {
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
class GUIOptions : public GUI::GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIOptions();
    virtual void OnShow();
    virtual void Close();
};
}

// FUNCTION: 0x0072EB40
GUI::GUIOptions::~GUIOptions()
{
}
