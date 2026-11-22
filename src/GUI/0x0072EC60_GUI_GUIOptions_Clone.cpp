// Candidate for 0x0072EC60 GUI::GUIOptions::Clone.

#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// The message headers carry incompatible private declarations for their peers.
// Keep each header's exported class name and scope its auxiliary declarations.
#include "Messages/MessageReceiver.h"

#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverBaseObserver
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver

#define std ObserverStorage
#define Observable ObserverObservable
#include "Messages/Observer.h"
#undef Observable
#undef std

#define std ObservableStorage
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std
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
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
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
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
    virtual void OnNotify(void* message);
};
}

namespace GUI {
class GUIOptions : public GUI::GUIScene {
public:
    char pad[0xC0 - sizeof(GUIScene)];
    GUIOptions(const GUIOptions& other) : GUIScene(other) {}
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIOptions();
    virtual void OnShow();
    virtual void Close();
};
}

// FUNCTION: 0x0072EC60
void* GUI::GUIOptions::Clone()
{
    return new GUIOptions(*this);
}

