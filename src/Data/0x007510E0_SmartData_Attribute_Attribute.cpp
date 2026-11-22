// Observable supplies a legacy vector declaration isolated from the STL used by ECString.
#define std ObservableStd
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef std
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class NoMemberLookup {};
class ExternalStorage {};
class ObserverNotificationStorage : public Messages::Observable {
public:
    ObserverNotificationStorage() { padding = 0; observers = 0; }
    int padding;
};
class ObserverNotification : public ObserverNotificationStorage {};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public N {
public:
    Attribute(void* unused);
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
};
}
// FUNCTION: 0x007510E0
template<>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::Attribute(void* unused) {}


