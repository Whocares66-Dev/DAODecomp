// Keep the unused STL vector pulled in by hash_map separate from the verified vector declaration.
#define vector msvc_vector
#include "SmartData/IAttribute.h"
#undef vector
#include "Messages/Observable.h"
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {}; class IndexedMemberLookup {};
class ObserverNotification : public Messages::Observable { public: ObserverNotification() : Messages::Observable((observers = 0, *this)) {} virtual ~ObserverNotification() {} };
template<class T, class L=NoMemberLookup, class S=InternalStorage, class N=ObserverNotification> class Attribute;
}
namespace ECBase {
template<class T> class ECDynArray { public: ECDynArray(const ECDynArray&); ~ECDynArray(); int pad[4]; };
}

namespace SmartData {
template<class T, class L, class S, class N> class Attribute : public IAttribute, public T, public N {
public: Attribute(const Attribute& other); virtual void* FindMember(unsigned int token); virtual ~Attribute();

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
    virtual void* GetOwner();
    virtual void RefreshData();
};
}
// FUNCTION: 0x005E5BA0
template<> SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : ECBase::ECDynArray<SmartData::Attribute<int> >(*(const ECBase::ECDynArray<SmartData::Attribute<int> >*)((const char*)&other + 12)) {}


