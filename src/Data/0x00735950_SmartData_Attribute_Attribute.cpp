#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// Observable declares its own minimal containers; isolate them from the VC8 STL.
#define std ObservableContainers
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef std
namespace SmartData {
class NoMemberLookup {};
class CustomStorage {};
class ObserverNotification : public Messages::Observable {
public:
    virtual ~ObserverNotification();
    int unk0C, unk10;
    // Initialize storage before installing this policy's virtual table.
    ObserverNotification()
        : Messages::Observable((unk0C = 0, unk10 = 0, observers = 0, *this)) {}
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public N {
public:
    Attribute(int unused);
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
// FUNCTION: 0x00735950
template<>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::Attribute(int unused) {}


