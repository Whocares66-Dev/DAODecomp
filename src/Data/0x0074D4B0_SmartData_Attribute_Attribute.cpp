#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// Observable's legacy vector declaration must coexist with the standard vector
// pulled in by IAttribute's hash_map include.
#define vector ObservableVector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef vector

namespace SmartData {
inline IAttribute::~IAttribute() {}

class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
    virtual void* FindMember(unsigned int token);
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
};
}

class ItemRepository;

// FUNCTION: 0x0074D4B0
template <>
SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}

