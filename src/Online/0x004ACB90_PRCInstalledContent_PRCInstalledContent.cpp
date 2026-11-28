extern "C" void __cdecl _invalid_parameter_noinfo();
#define _VECTOR_
namespace std
{
template <class T> class vector
{
  public:
    vector(unsigned);
    vector(const vector &);
    ~vector();
    void _Tidy() throw();
    void push_back(const T &);
    void insert(void *, vector *, T *, const T &);
    unsigned size() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    T &operator[](unsigned i)
    {
        return i < size() ? first[i] : s_default;
    }
    static T s_default;
    int unk0;
    T *first;
    T *last;
    T *end;
};
} // namespace std
namespace std
{
template <> inline vector<unsigned>::~vector()
{
    ((vector<void *> *)this)->_Tidy();
}
} // namespace std
#include "Messages/MessageObserver.h"
#include "Messages/IObservable.h"
namespace Messages
{
class Observable : public IObservable
{
  public:
    virtual ~Observable();
    virtual void AddObserver(void *);
    virtual void RemoveObserver(void *);
    virtual void NotifyObservers(void *);
};
} // namespace Messages
// The shared IAttribute header incorrectly marks HasMember and GetMemberId
// pure; the SmartObject vtable inherits their concrete implementations.
namespace SmartData
{
class IAttribute
{
  public:
    virtual void *FindMember(unsigned int) = 0;
    virtual ~IAttribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void *) = 0;
    virtual void RemoveMember(unsigned int) = 0;
    virtual unsigned char SetMemberName(void *, unsigned int) = 0;
    virtual unsigned int GetMemberId(void *);
    virtual void *GetMemberName(unsigned int) = 0;
    virtual void vf20() = 0;
    virtual void NotifyObservers() = 0;
    virtual void SetFromText(void *) = 0;
    virtual void *GetTextInto(void *) = 0;
    virtual void *GetText(void *) = 0;
    virtual double GetNumber() = 0;
    virtual int *GetTypeTag() = 0;
    virtual bool SetFromAttribute(void *) = 0;
    virtual int GetMemberCount();
    virtual void *CreateMemberIterator();
    virtual void vf48();
    virtual void *GetOwner();
    virtual void RefreshData();
};
} // namespace SmartData
namespace std
{
class wstring
{
  public:
    wstring();
    wstring(const wchar_t *);
    ~wstring();
    wstring &operator=(const wstring &);
    const wchar_t *c_str() const
    {
        const wchar_t *p = *(const wchar_t *const *)storage;
        if (cap < 8)
            p = (const wchar_t *)storage;
        return p;
    }
    unsigned size() const
    {
        return sz;
    }
    int alloc;
    int storage[4];
    unsigned sz, cap;
};
} // namespace std
namespace Online
{
struct EntitlementInfo
{
    std::wstring microContentId;
    unsigned id;
    unsigned unk20;
    std::wstring title;
};
} // namespace Online
namespace ECBase
{
struct AddInRecord
{
    std::wstring unk0, microContentId, name, description, image, rating, ratingDescription, unkC4, releaseDate, version,
        gameVersion, publisher;
    int unk150[3];
    bool bioWareContent, status, requiresAuthorization, authorized, hadAuthenticationFailures;
    char pad161[0x13];
    bool detailsViewed;
    char pad175[2];
    bool meetsRequirements;
    char pad178[0x11c];
    std::vector<Online::EntitlementInfo> entitlements;
};
class ECString;
template <class T> class ECDynArray;
template <class K> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
} // namespace ECBase
namespace SmartData
{
class NoMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template <class T, class L, class S, class N> class Attribute : public IAttribute
{
  public:
    Attribute(const T &) throw();
    ~Attribute() throw();
    virtual void *FindMember(unsigned int);
    virtual void AddMember(unsigned int, void *);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void *, unsigned int);
    virtual void *GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *);
    virtual void *GetTextInto(void *);
    virtual void *GetText(void *);
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *);
    virtual void SetValue(T);
    T *Get();
    int pad[3];
};
template <class T>
class Attribute<ECBase::ECDynArray<T>, NoMemberLookup, InternalStorage, ObserverNotification> : public IAttribute
{
  public:
    Attribute(const ECBase::ECDynArray<T> &);
    ~Attribute() throw();
    virtual void *FindMember(unsigned int);
    virtual void AddMember(unsigned int, void *);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void *, unsigned int);
    virtual void *GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *);
    virtual void *GetTextInto(void *);
    virtual void *GetText(void *);
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *);
    virtual void SetValue(const ECBase::ECDynArray<T> &);
    T *Get();
    int pad[3];
};
template <> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> : public IAttribute
{
  public:
    Attribute(void *);
    ~Attribute() throw();
    virtual void *FindMember(unsigned int);
    virtual void AddMember(unsigned int, void *);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void *, unsigned int);
    virtual void *GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *);
    virtual void *GetTextInto(void *);
    virtual void *GetText(void *);
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *);
    virtual void SetValue(const std::wstring &);
    std::wstring *Get();
    int pad[3];
};
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                InternalStorage, ObserverNotification> : public IAttribute,
                                                         public Messages::Observable
{
  public:
    virtual void *FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void *);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void *, unsigned int);
    virtual void *GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *);
    virtual void *GetTextInto(void *);
    virtual void *GetText(void *);
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *);
    virtual void *CreateMemberIterator();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                  InternalStorage, ObserverNotification>
    SmartAttribute;
class SmartObject : public Messages::MessageObserver, public SmartAttribute
{
  public:
    SmartObject();
    virtual Messages::ClassInfo *GetClassInfo();
    virtual Messages::MessageObserver *Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
    virtual void *GetOwner();
};
} // namespace SmartData
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    AttrInt;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    AttrBool;
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    AttrStr;
unsigned int Crc32Wide(const wchar_t *, int);
class PRCContent : public SmartData::SmartObject
{
  public:
    PRCContent();
    virtual ~PRCContent();
    static int s_nextId;
    char pad0[0x58 - 0x24];
    AttrInt a58, a68;
    AttrBool a78, a88, a98;
    AttrStr aA8;
};

typedef SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    AttrInts;
typedef SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                             SmartData::InternalStorage, SmartData::ObserverNotification>
    AttrStrings;
class PRCInstalledContent : public PRCContent
{
  public:
    PRCInstalledContent(ECBase::AddInRecord &record);
    virtual ~PRCInstalledContent();
    char p0[0x18];
    AttrStr aD0;
    char p1[0x18];
    AttrStr aF8;
    char p2[0x18];
    AttrBool a120, a130, a140, a150;
    AttrStr a160;
    char p3[0x18];
    AttrStr a188;
    char p4[0x18];
    AttrStr a1B0;
    char p5[0x18];
    AttrStr a1D8;
    char p6[0x18];
    AttrStr a200;
    char p7[0x18];
    AttrStr a228;
    char p8[0x18];
    AttrStr a250;
    char p9[0x18];
    AttrInts a278;
    char p10[0xc];
    AttrStrings a294;
    char p11[0xc];
    AttrStrings a2B0;
    char p12[0xc];
    AttrBool a2CC;
};
// FUNCTION: 0x004ACB90
PRCInstalledContent::PRCInstalledContent(ECBase::AddInRecord &record)
    : aD0(&std::wstring()), aF8(&std::wstring()), a120(false), a130(false), a140(false), a150(false),
      a160(&std::wstring()), a188(&std::wstring()), a1B0(&std::wstring()), a1D8(&std::wstring()), a200(&std::wstring()),
      a228(&std::wstring()), a250(&std::wstring()), a278(*(ECBase::ECDynArray<int> *)&std::vector<unsigned>(0)),
      a294(*(ECBase::ECDynArray<ECBase::ECString> *)&std::vector<std::wstring>(0)),
      a2B0(*(ECBase::ECDynArray<ECBase::ECString> *)&std::vector<std::wstring>(0)), a2CC(false)
{
    SmartData::SmartAttribute *nm = this;
    {
        std::wstring name(L"Name");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &aD0);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"MicroContentID");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &aD0);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Status");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a120);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"HadAuthenticationFailures");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a130);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"RequiresAuthorization");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a140);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Authorized");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a150);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"ReleaseDate");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a160);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Version");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a188);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Publisher");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a1B0);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Rating");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a1D8);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"RatingDescription");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a200);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Description");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a228);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Image");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a250);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"PreRequisites");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a278);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"PreRequisiteMicroContentIDs");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a294);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"PreRequisiteTitles");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a2B0);
        nm->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"UpdateAvailable");
        unsigned key = Crc32Wide(name.c_str(), name.size());
        nm->AddMember(key, &a2CC);
        nm->SetMemberName(&name, key);
    }

    *aD0.Get() = record.name;
    *aF8.Get() = record.microContentId;
    *a120.Get() = record.status;
    *a160.Get() = record.releaseDate;
    *a188.Get() = record.version;
    *a1B0.Get() = record.publisher;
    *a1D8.Get() = record.rating;
    *a200.Get() = record.ratingDescription;
    *a228.Get() = record.description;
    *a250.Get() = record.image;
    *a88.Get() = record.bioWareContent;
    a130.SetValue(record.hadAuthenticationFailures);
    *a98.Get() = record.meetsRequirements;
    a140.SetValue(record.requiresAuthorization);
    a150.SetValue(record.authorized);
    aA8.SetValue(record.gameVersion);
    a78.SetValue(record.detailsViewed);
    a2CC.SetValue(false);
    for (unsigned i = 0, offset = i; i < record.entitlements.size(); ++i, offset += sizeof(Online::EntitlementInfo))
    {
        const unsigned &value =
            ((i < record.entitlements.size()) ? *(Online::EntitlementInfo *)((char *)record.entitlements.first + offset)
                                              : std::vector<Online::EntitlementInfo>::s_default)
                .id;
        std::vector<unsigned> *v = (std::vector<unsigned> *)a278.Get();
        unsigned n = v->size();
        unsigned cap = v->first == 0 ? 0 : v->end - v->first;
        if (n < cap)
        {
            unsigned *dest = v->last;
            *dest = value;
            v->last = dest + 1;
        }
        else
        {
            unsigned *where = v->last;
            if (v->first > where)
                _invalid_parameter_noinfo();
            int out[2];
            v->insert(out, v, where, value);
        }
        ((std::vector<std::wstring> *)a294.Get())
            ->push_back(((i < record.entitlements.size())
                             ? *(Online::EntitlementInfo *)((char *)record.entitlements.first + offset)
                             : std::vector<Online::EntitlementInfo>::s_default)
                            .microContentId);
        ((std::vector<std::wstring> *)a2B0.Get())
            ->push_back(((i < record.entitlements.size())
                             ? *(Online::EntitlementInfo *)((char *)record.entitlements.first + offset)
                             : std::vector<Online::EntitlementInfo>::s_default)
                            .title);
    }
    aD0.NotifyObservers();
    aF8.NotifyObservers();
    a120.NotifyObservers();
    a160.NotifyObservers();
    a188.NotifyObservers();
    a1B0.NotifyObservers();
    a1D8.NotifyObservers();
    a200.NotifyObservers();
    a228.NotifyObservers();
    a250.NotifyObservers();
    a88.NotifyObservers();
    a278.NotifyObservers();
    a294.NotifyObservers();
    a2B0.NotifyObservers();
    a98.NotifyObservers();
}
