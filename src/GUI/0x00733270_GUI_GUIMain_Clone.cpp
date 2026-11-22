#include <stddef.h>
// The recovered headers carry different declarations for their dependencies.
// Keep each dependency local to the header that describes its layout.
#include "Messages/MessageReceiver.h"
// These two slots have inherited implementations at 0x00407230 and
// 0x00406000. Bind the header's trailing "= 0" to layout-neutral constants
// so the declarations retain their signatures and occupy their original slots.
#define HasMember(parameter) HasMember(parameter); static const int hasMemberPureSpecifier
#define GetMemberId(parameter) GetMemberId(parameter); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include <vector>

#define MessageReceiver MessageObserverReceiverBase
#define Observer MessageObserverNotificationBase
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver

#define std ObserverContainers
#define Observable ObservedObject
#include "Messages/Observer.h"
#undef Observable
#undef std

#define std ObservableContainers
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std

void* operator_new(unsigned int size);

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int unk[4];
};
class NamedMemberLookup {};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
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
};
}

namespace GUI {
class GUIScene : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public Messages::Observable {
public:
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void OnNotify(void* message);
    virtual ~GUIScene();
    int pad[(0xC0 - 0x1C - 12) / 4];
};

class GUIMain : public GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIMain();
    virtual void OnShow();
    virtual void Close();
    __forceinline GUIMain(const GUIMain& other) : GUIScene(other), GUIMain_data(other.GUIMain_data) {}
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUIMain_data;
};
}

// FUNCTION: 0x00733270
void* GUI::GUIMain::Clone()
{
    return new GUI::GUIMain(*this);
}
