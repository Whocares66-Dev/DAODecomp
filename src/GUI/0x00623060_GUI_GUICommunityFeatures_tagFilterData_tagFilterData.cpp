// These slots inherit the named IAttribute implementations.
#define HasMember(id) HasMember(id); static const int hasMemberPureMarker
#define GetMemberId(name) GetMemberId(name); static const int memberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"
// Isolate the embedded container and observer views from the receiver header.
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
// Load the standard dependencies before adapting the specialization's declarations.
#include <windows.h>
#include <xstring>
#include <xlocale>
namespace std { template<> const ctype<wchar_t>& use_facet<ctype<wchar_t> >(const locale&); }
#include <string>
#include <sstream>
#include <memory>
#include <vector>
// Retain out-of-line lifetime operations and the standard copy assignment slot.
#define __forceinline template<class Unused> inline
#define s_emptyChars s_emptyChars[]; unsigned GetLength() const { return textref().length(); } static wchar_t s_emptyCharsDeclaration
#define throw(...) ; void AdoptedUnusedDestructorBody()
#define size_type size_type; basic_string(const wchar_t*); basic_string& operator=(const basic_string&); typedef unsigned AdoptedStringSize
#include "ECBase/ECString.h"
#undef s_emptyChars
#undef size_type
#undef throw
#undef __forceinline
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
    Attribute(const std::wstring& value);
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
    virtual void* RegisterClass();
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

        tagFilterData(std::wstring name, ShotFilter value);
        virtual ~tagFilterData();
    };
};
}

template<class A>
__forceinline void RegisterMember(A* attributes, SmartData::IAttribute* member, std::wstring key);


#pragma strict_gs_check(on)
// FUNCTION: 0x00623060
GUI::GUICommunityFeatures::tagFilterData::tagFilterData(std::wstring name, ShotFilter value)
    : sFilterName(std::wstring())
{
    RegisterMember(static_cast<SmartData::IAttribute*>(this), &sFilterName, L"sFilterName");
    sFilterName.Get()->std::wstring::operator=(name);
    filter = value;
}

template<class A>
__forceinline void RegisterMember(A* attributes, SmartData::IAttribute* member, std::wstring key)
{
    unsigned int id = Crc32Wide((void*)(key._Myres >= 8 ? key.heap : key.buffer), key._Mysize);
    attributes->AddMember(id, member);
    attributes->SetMemberName(&key, id);
}

