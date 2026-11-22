// These headers also describe partial views of classes owned by the other
// headers. Give those views distinct names within this translation unit.
#include "Messages/MessageReceiver.h"
#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverListener
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver

#include "SmartData/IAttribute.h"

#define Observable ObserverObservable
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Observable

#define Observer ObservableListener
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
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
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>, public Messages::Observable {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad28[0x40 - 0x28];
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    ~SynchSafePointer();
    int unk0;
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
    char pad0[0x58 - 0x40];
};

class GUIMap : public GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIMap();
    virtual void OnShow();
    virtual void Close();
    void ReleaseMaskResources();
    char pad1[0xc0 - 0x58];
    bool maskActive;
    char pad2[7];
    Multithreading::SynchSafePointer holder;
};
}

// FUNCTION: 0x0072F2D0
GUI::GUIMap::~GUIMap()
{
    ReleaseMaskResources();
}
