#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include <vector>
class CCCreature;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
template<class T> class IndexedPointerMemberLookup {};
template<class T> class InternalStorage {
public:
    int unk00;
    std::vector<unsigned int> value;
    InternalStorage(const std::vector<unsigned int>& other) : value(other) { unk00 = 0; }
};
class ObserverNotification {
public:
    virtual ~ObserverNotification() {}
};
template<class T, template<class> class L, template<class> class S, class N>
class Attribute : public IAttribute, public S<T>, public N {
public:
    Attribute(void* other);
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
// FUNCTION: 0x0072ACD0
template<>
SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : InternalStorage<ECBase::ECDynArray<CCCreature*> >(*(std::vector<unsigned int>*)((char*)other + 12)) {}

