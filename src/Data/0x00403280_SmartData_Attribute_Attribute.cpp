#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#define vector ObservableVector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef vector
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification : public Messages::Observable {
public:
    static const Messages::Observable& Initialize(Messages::Observable* self) { self->observers = 0; return *self; }
    ObserverNotification() : Messages::Observable(Initialize(this)) {}
};
class Storage {
public:
    Storage(void* v) : value(*(ECBase::ECString*)v) {}
    ECBase::ECString value;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage, public ObserverNotification {
public:
    Attribute(void* value);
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
    virtual void vf48();
};
}
// FUNCTION: 0x00403280
template<>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value) : Storage(value) {}


