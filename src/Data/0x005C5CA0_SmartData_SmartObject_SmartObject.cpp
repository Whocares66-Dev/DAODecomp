// Observable's legacy support types are private to this header.
#define Observer ObservableObserver
#define vector ObservableVector
#include "Messages/Observable.h"
#undef vector
#undef Observer
#include "Messages/MessageObserver.h"
// This vftable uses the named base implementations. Consume the header's
// pure initializers as static constants, retaining the actual virtual methods.
#define HasMember(args) HasMember(args); static const int HasMemberPureMarker
#define GetMemberId(args) GetMemberId(args); static const int GetMemberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

namespace ECBase {
template<class K> struct ECHashParams : stdext::hash_compare<K> {};
template<class K, class V, class P> class ECHashMap : public stdext::hash_map<K,V,P> {
public:
    int unk28, unk2c;
    ECHashMap() : unk28(0), unk2c(0) {}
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


