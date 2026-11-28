#include <hash_map>
struct ClassInfo
{
    int id;
    ClassInfo *parent;
};

namespace std
{
template <> struct vector<unsigned int>
{
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    int pad[4];
};
template <> struct vector<void *>
{
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    int pad[4];
};
} // namespace std
namespace std
{
template <> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >
{
  public:
    basic_string();
    basic_string(const wchar_t *s);
    basic_string(const basic_string &source);
    ~basic_string();
    int unk0;
    int u[4];
    unsigned int size;
    unsigned int cap;
    void *Data()
    {
        return cap >= 8 ? (void *)u[0] : (void *)u;
    }
};
} // namespace std

namespace ECBase
{
template <class K, class V, class P> struct ECHashMap;
template <class T> struct ECHashParams;
struct ECString;

} // namespace ECBase

namespace Messages
{
class MessageReceiver
{
  public:
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void *RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer
{
  public:
    virtual void OnNotify(void *message) = 0;
    virtual void OnNotifierDestroyed(void *attribute);
    virtual ~Observer();
    std::vector<void *> observed;
};
class MessageObserver : public MessageReceiver, public Observer
{
  public:
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void *RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void *message);
};
} // namespace Messages

namespace SmartData
{
class IAttribute;
}
namespace ECBase
{
template <class K, class V, class P> struct ECHashMap;
template <class T> struct ECHashParams;
} // namespace ECBase
typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > Tmp38;
namespace SmartData
{
class IAttribute
{
  public:
    virtual void FindMember();
    virtual void vf04();
    virtual void HasMember();
    virtual void AddMember(unsigned int key, void *value);
    virtual void RemoveMember(unsigned int key);
    virtual void SetMemberName(void *name, unsigned int key);
    virtual unsigned int GetMemberId(void *name);
};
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
    Attribute(const std::wstring &src);
    ~Attribute();
    int pad[10];
};
template <>
struct Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                 InternalStorage, ObserverNotification> : public IAttribute,
                                                          public AttrB
{
  public:
    Attribute(const Tmp38 &src);
    ~Attribute();
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void *value)
    {
    }
    virtual void RemoveMember(unsigned int key)
    {
    }
    virtual void SetMemberName(void *name, unsigned int key)
    {
    }
    int pad[13];
};

class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >,
                                     NamedMemberLookup, InternalStorage, ObserverNotification>
{
  public:
    SmartObject();
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void *RegisterClass();
    virtual ~SmartObject();
};
} // namespace SmartData

namespace SmartData
{
class TokenData
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(void *name, unsigned int hash);
    virtual unsigned int GetHash(void *name);
};
class TokenManager
{
  public:
    static TokenManager *Get();
    void SetObject(unsigned int hash, void *obj);
    int unk0;
    TokenData tokenData;
};
} // namespace SmartData

namespace ECBase
{
template <class K> struct ECHashParams : stdext::hash_compare<K>
{
};
template <class K, class V, class P> struct ECHashMap : stdext::hash_map<K, V, P>
{
    int unk28, unk2c;
    ECHashMap() : unk28(0), unk2c(0)
    {
    }
};
} // namespace ECBase
typedef SmartData::Attribute<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
    SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
    AttrMap;
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    AttrString;

namespace Eclipse
{
class GroupedInputMappings : public SmartData::SmartObject
{
  public:
    GroupedInputMappings();
    GroupedInputMappings(const GroupedInputMappings &other);
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void *RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GroupedInputMappings();
    static ClassInfo s_classInfo;
    static void *StaticClassInfo();
    AttrMap attrMap;
    AttrString attrString;
    std::wstring name;
    std::vector<unsigned int> ids;
};
} // namespace Eclipse

unsigned int Crc32Wide(void *data, int length);
void *StaticClassInfo();
void RegisterMessageHandlers_();

// FUNCTION: 0x00895330
Eclipse::GroupedInputMappings::GroupedInputMappings() : attrMap(Tmp38()), attrString(std::wstring()), ids(0)
{
    {
        std::wstring s(L"InputMappings");
        SmartData::TokenManager *tm = SmartData::TokenManager::Get();
        unsigned int h = Crc32Wide(s.Data(), s.size);
        tm->SetObject(h, this);
        tm->tokenData.vf14(&s, h);
    }
    {
        std::wstring s(L"Mappings");
        unsigned int h = Crc32Wide(s.Data(), s.size);
        SmartData::IAttribute *a = (SmartData::IAttribute *)((char *)this + 0x1c);
        a->AddMember(h, (char *)this + 0x58);
        a->SetMemberName(&s, h);
    }
    {
        std::wstring s(L"RemappingError");
        unsigned int h = Crc32Wide(s.Data(), s.size);
        SmartData::IAttribute *a = (SmartData::IAttribute *)((char *)this + 0x1c);
        a->AddMember(h, (char *)this + 0x94);
        a->SetMemberName(&s, h);
    }
    if (*(int *)StaticClassInfo() == -1)
    {
        this->SmartData::SmartObject::RegisterClass();
        this->Eclipse::GroupedInputMappings::RegisterMessageHandlers();
    }
}
