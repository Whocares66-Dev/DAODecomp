// Keep the legacy observable vector layout separate from the VC8 STL.
#define vector ObservableVector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef vector
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
class CCCreature;

namespace Messages {

}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

inline IAttribute::~IAttribute() {}

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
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

// FUNCTION: 0x0072A530
template <>
SmartData::Attribute<CCCreature*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
