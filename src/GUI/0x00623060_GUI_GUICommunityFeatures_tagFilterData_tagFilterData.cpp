#include <Messages/MessageObserver.h>
#include <Messages/IObservable.h>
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

namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
template<> basic_string<wchar_t>& basic_string<wchar_t>::operator=(const basic_string<wchar_t>&);
}

namespace ECBase {
class ECString : public std::wstring {
public:
    __forceinline ECString(const wchar_t* text) : std::wstring(text) {}
};
template<class T> struct ECHashParams : stdext::hash_compare<T> {};
template<class K, class V, class P> class ECHashMap : public stdext::hash_map<K,V,P> {
    int unk28, unk2C;
};
}

namespace Messages {
class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void*);
    virtual void RemoveObserver(void*);
    virtual void NotifyObservers(void*);
    void* observers;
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

unsigned int Crc32Wide(const wchar_t* data, int length);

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
__forceinline void RegisterMember(A* attributes, SmartData::IAttribute* member, ECBase::ECString key);

// FUNCTION: 0x00623060
GUI::GUICommunityFeatures::tagFilterData::tagFilterData(std::wstring name, ShotFilter value)
    : sFilterName(std::wstring())
{
    RegisterMember(static_cast<SmartData::IAttribute*>(this), &sFilterName, L"sFilterName");
    sFilterName.Get()->std::wstring::operator=(name);
    filter = value;
}

template<class A>
__forceinline void RegisterMember(A* attributes, SmartData::IAttribute* member, ECBase::ECString key)
{
    unsigned int id = Crc32Wide(key.c_str(), key.length());
    attributes->AddMember(id, member);
    attributes->SetMemberName(&key, id);
}

