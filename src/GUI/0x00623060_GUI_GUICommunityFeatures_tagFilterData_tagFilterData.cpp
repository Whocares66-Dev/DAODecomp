// These slots inherit the named IAttribute implementations.
#define HasMember(id) HasMember(id); static const int hasMemberPureMarker
#define GetMemberId(name) GetMemberId(name); static const int memberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"
// Isolate the embedded container and observer views from the receiver header.
#include "Messages/Observable.h"
// Load the standard dependencies before adapting the specialization's declarations.
#include <windows.h>
#include <xstring>
#include <xlocale>
namespace std { template<> const ctype<wchar_t>& use_facet<ctype<wchar_t> >(const locale&); }
#include <string>
#include <sstream>
#include <memory>
#include <vector>
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass



namespace ECBase {
template<class T> struct ECHashParams : stdext::hash_compare<T> {};
template<class K, class V, class P> class ECHashMap : public stdext::hash_map<K,V,P> {
    int unk28, unk2C;
};
}

namespace SmartData {
class NamedMemberLookup;
class NoMemberLookup;
class InternalStorage;
class ObserverNotification : public Messages::Observable {};

template<class T, class L, class S, class N>
class Attribute : public IAttribute, public N {
public:
    Attribute(const ECBase::ECString& value);
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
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
    T* Get();
    T value;
};

typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > MemberMap;
class SmartObject : public Messages::MessageObserver,
                    public Attribute<MemberMap, NamedMemberLookup, InternalStorage, ObserverNotification> {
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
class GUIScreenshotInfo;
typedef bool (__cdecl *ShotFilter)(GUIScreenshotInfo*);

class GUICommunityFeatures {
public:
    class tagFilterData : public SmartData::SmartObject {
    public:
        SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                             SmartData::InternalStorage, SmartData::ObserverNotification> sFilterName;
        ShotFilter filter;

        tagFilterData(ECBase::ECString name, ShotFilter value);
        virtual ~tagFilterData();
    };
};
}

template<class A>
__forceinline void RegisterMember(A* attributes, SmartData::IAttribute* member, ECBase::ECString key);


#pragma strict_gs_check(on)
// FUNCTION: 0x00623060
GUI::GUICommunityFeatures::tagFilterData::tagFilterData(ECBase::ECString name, ShotFilter value)
    : sFilterName(ECBase::ECString())
{
    RegisterMember(static_cast<SmartData::IAttribute*>(this), &sFilterName, L"sFilterName");
    *sFilterName.Get() = name;
    filter = value;
}

template<class A>
__forceinline void RegisterMember(A* attributes, SmartData::IAttribute* member, ECBase::ECString key)
{
    unsigned int id = Crc32Wide((void*)key.c_str(), key.size());
    attributes->AddMember(id, member);
    attributes->SetMemberName(&key, id);
}

