#include "ECBase/ECString.h"
#include "Messages/MessageObserver.h"
// These two methods have inherited implementations, despite the shared header's pure specifiers.
#define HasMember(...) HasMember(__VA_ARGS__); static const int hasMemberPureMarker
#define GetMemberId(...) GetMemberId(__VA_ARGS__); static const int getMemberIdPureMarker
#include "SmartData/IAttribute.h"
#undef HasMember
#undef GetMemberId
#include "Messages/Observable.h"

namespace ECBase {
template<class T> class ECHashParams;
template<class K,class V,class P> class ECHashMap;
class ECString;
}
namespace SmartData {
class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
}
namespace SmartData {
template<class T,class L,class S,class N> class Attribute {
public:
    Attribute(const T&) throw();
    ~Attribute() throw();
    int pad[4];
};
template<> class Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> {
public:
    Attribute(void*);
    ~Attribute();
    int pad[10];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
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
    int pad[12];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}
namespace GUI {
class GeneralScoreboardEntry : public SmartData::SmartObject {
public:
    GeneralScoreboardEntry();
    virtual ~GeneralScoreboardEntry();
    SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr58;
    SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr80,attr90,attrA0;
    SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrB0,attrC0;
};
}
unsigned int Crc32Wide(void*,int);
// A member registered under its name's hash: the name is the caller's temporary (AGENTS.md).
static __forceinline void RegisterNamedMember(SmartData::IAttribute* p, const ECBase::ECString& name, void* attr)
{
    unsigned int crc = Crc32Wide((void*)name.c_str(), name.size());
    p->AddMember(crc, attr);
    p->SetMemberName((void*)&name, crc);
}

// FUNCTION: 0x0072CDD0
GUI::GeneralScoreboardEntry::GeneralScoreboardEntry() : attr58(&ECBase::ECString()), attr80(0), attr90(0), attrA0(0), attrB0(false), attrC0(false)
{
    SmartData::IAttribute* p = this;
    RegisterNamedMember(p, L"Name", &attr58);
    RegisterNamedMember(p, L"Victories", &attr80);
    RegisterNamedMember(p, L"Defeats", &attr90);
    RegisterNamedMember(p, L"Fatalities", &attrA0);
    RegisterNamedMember(p, L"Qualified", &attrB0);
    RegisterNamedMember(p, L"Dead", &attrC0);
}
