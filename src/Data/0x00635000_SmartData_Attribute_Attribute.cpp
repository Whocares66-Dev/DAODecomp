#define vector ObservableVector
#include "Messages/Observable.h"
#undef vector
#define _HASH_MAP_
#include "SmartData/IAttribute.h"
#undef _HASH_MAP_

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(const ECDynArray& other);
    void _Tidy() throw();
    ~ECDynArray() { _Tidy(); }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}
class ObjectIDArrayMemberLookup {};
namespace SmartData {
class InternalStorage {};
class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification() : Messages::Observable((observers = 0, *this)) {}
};
class Storage {
public:
    Storage(void* v) : vec(*static_cast<ECBase::ECDynArray<unsigned int>*>(v)) {}
    ECBase::ECDynArray<unsigned int> vec;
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
};
}
// FUNCTION: 0x00635000
template<>
SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value) : Storage(value) {}
