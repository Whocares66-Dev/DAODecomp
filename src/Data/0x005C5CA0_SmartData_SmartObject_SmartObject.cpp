#include "Messages/MessageObserver.h"
#include "Messages/IObservable.h"
#include <hash_map>
// Local correction: the shared header marks HasMember and GetMemberId pure,
// but this vftable inherits their named IAttribute implementations.
class Stub {
public:
    void* GetAddress_0xC();
    class TailCallVirtual {
    public:
        void TailCallVirtual_0xC(void* owner);
    };
};
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int token) = 0;
    virtual ~IAttribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value) = 0;
    virtual void RemoveMember(unsigned int key) = 0;
    virtual unsigned char SetMemberName(void* name, unsigned int key) = 0;
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key) = 0;
    virtual void vf20() = 0;
    virtual void NotifyObservers() = 0;
    virtual void SetFromText(void* text) = 0;
    virtual void* GetTextInto(void* outText) = 0;
    virtual void* GetText(void* out) = 0;
    virtual double GetNumber() = 0;
    virtual int* GetTypeTag() = 0;
    virtual bool SetFromAttribute(void* other) = 0;
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();


};
}



namespace ECBase {
template<class K> struct ECHashParams : stdext::hash_compare<K> {};
template<class K, class V, class P> class ECHashMap : public stdext::hash_map<K,V,P> {
public:
    int unk28, unk2c;
    ECHashMap() : unk28(0), unk2c(0) {}
};
}
namespace Messages {
class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void*);
    virtual void RemoveObserver(void*);
    virtual void NotifyObservers(void*);
};
}
namespace SmartData {
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute : public IAttribute, public Messages::Observable {
public:
    Attribute(const T&);
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();

    virtual void AddMember(unsigned int,void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*,unsigned int);

    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}
// FUNCTION: 0x005C5CA0
SmartData::SmartObject::SmartObject() : Attribute(ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >()) {}


