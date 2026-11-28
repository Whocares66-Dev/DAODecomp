#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"

// These library operations are supplied out of line by the executable.
namespace std
{
template <> wstring::basic_string(const wchar_t *);
template <> wstring::~basic_string();
template <> void vector<void *>::_Tidy() throw();
} // namespace std
namespace stdext
{
template <> void hash_map<int, int>::clear();
}

// Integer storage keeps MSVC8's stack-buffer classification consistent with
// the original while constructing and destroying the real library string.
struct StringPlacementTag
{
};
__forceinline void *operator new(size_t, void *storage, StringPlacementTag) throw()
{
    return storage;
}
struct WideStringTemporary
{
    int storage[sizeof(std::wstring) / sizeof(int)];
    __forceinline WideStringTemporary(const wchar_t *text)
    {
        new (this, StringPlacementTag()) std::wstring(text);
    }
    __forceinline ~WideStringTemporary()
    {
        ((std::wstring *)this)->~basic_string();
    }
};

#include "Messages/Private/ObserverArray.h"

namespace ECBase
{
template <class K, class V, class P> struct ECHashMap;
template <class T> struct ECHashParams;
struct ECString;
} // namespace ECBase

namespace SmartData
{
class AttrB
{
  public:
    virtual void GetOwnerB();
};

struct NamedMemberLookup;
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template <class A, class B, class C, class D> struct Attribute
{
    Attribute(void *src);
    ~Attribute();
    int pad[10];
};
template <>
struct Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                 InternalStorage, ObserverNotification> : public IAttribute,
                                                          public AttrB
{
  public:
    Attribute(void *src);
    ~Attribute();
    virtual void *FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void *value)
    {
    }
    virtual void RemoveMember(unsigned int key)
    {
    }
    virtual unsigned char SetMemberName(void *name, unsigned int key)
    {
        return 0;
    }
    virtual int IAttribute::HasMember(unsigned int id);
    virtual unsigned int IAttribute::GetMemberId(void *name);
    virtual void *GetMemberName(unsigned int key);
    virtual void *CreateMemberIterator();
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *text);
    virtual void *GetTextInto(void *outText);
    virtual void *GetText(void *out);
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *other);
    int pad[13];
};

class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >,
                                     NamedMemberLookup, InternalStorage, ObserverNotification>
{
  public:
    SmartObject(void *unused);
    virtual Messages::ClassInfo *GetClassInfo();
    virtual Messages::MessageObserver *Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};

class TokenData
{
  public:
    virtual void FindMember();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual unsigned int GetHash(void *name);
};
class TokenManager
{
  public:
    static TokenManager *Get();
    void ClearObject(unsigned int hash);
    int unk0;
    TokenData tokenData;
};
} // namespace SmartData

namespace Eclipse
{
class GroupedInputMappings : public SmartData::SmartObject
{
  public:
    GroupedInputMappings(const GroupedInputMappings &other);
    virtual Messages::ClassInfo *GetClassInfo();
    virtual Messages::MessageObserver *Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GroupedInputMappings();
    static Messages::ClassInfo s_classInfo;
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                         SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        attrMap;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attrString;
    std::wstring name;
    std::vector<void *> ids;
};
} // namespace Eclipse

// FUNCTION: 0x008949F0
Eclipse::GroupedInputMappings::~GroupedInputMappings()
{
    SmartData::IAttribute *a = this;
    {
        WideStringTemporary s1(L"RemappingError");
        a->RemoveMember(a->GetMemberId(&s1));
    }
    {
        WideStringTemporary s2(L"Mappings");
        a->RemoveMember(a->GetMemberId(&s2));
    }
    {
        WideStringTemporary s3(L"InputMappings");
        SmartData::TokenManager *tm = SmartData::TokenManager::Get();
        tm->ClearObject(tm->tokenData.GetHash(&s3));
    }
    ((stdext::hash_map<int, int> *)((Stub *)&attrMap)->GetAddress_0xC())->clear();
    ((ECBase::ECDynArray<void *> *)&ids)->Clear(false);
}
