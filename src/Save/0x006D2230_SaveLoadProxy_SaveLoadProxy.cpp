
// best attempt, score 1136 (0 = match), haiku, from a run that did not finish (no-result: rate limited: claude usage limit: You've hit your weekly limit Â· resets Nov 24, 4pm (America/Los_Angeles))
namespace std {
template<class T> struct char_traits;
template<class T> class allocator;
template<class T, class Traits, class Alloc> class basic_string;
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    typedef unsigned int size_type;
    basic_string();
    basic_string(const wchar_t*);
    ~basic_string();
    const wchar_t* c_str() const { return capacity >= 8 ? ptr : (const wchar_t*)&ptr; }
    size_type size() const { return length; }
    int unk0;
    wchar_t* ptr;
    int unk8[3];
    unsigned int length;
    unsigned int capacity;
};
}
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#define DAO_ADOPT_STORE_TYPES
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
template<> std::vector<void*>::vector(unsigned int);
template<> void std::vector<void*>::_Tidy() throw();
namespace ECBase {
template <class T> class ECDynArray {
public:
    void ReserveIfAboveSize(unsigned int n);
    int pad[3];
};
template <class K, class V, class P> class ECHashMap {
public:
    int pad;
};
template <class K> class ECHashParams {
public:
    int pad;
};
class ECString;
}
extern ECBase::ECString g_emptyString;

struct HeroInfo;
struct SaveFileInfo;

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class NamedMemberLookup {};
class NoMemberLookup {};
class IndexedPointerMemberLookup {};
class InternalStorage {};


class ObserverNotification {
public:
    virtual ~ObserverNotification();
    int pad;
};

template <class T, class L, class S, class N> class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(const T& value) throw();
    ~Attribute();
    virtual void* FindMember(unsigned int token);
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
    int pad0[1];
};

template <class K, class V, class P>
class Attribute<ECBase::ECHashMap<K, V, P>, NamedMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute, public ObserverNotification {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    int pad0[12];
};

template <class L, class S, class N>
class Attribute<ECBase::ECString, L, S, N> : public IAttribute, public ObserverNotification {
public:
    Attribute(const std::wstring& value);
    Attribute(const ECBase::ECString& value);
    ~Attribute();
    virtual void* FindMember(unsigned int token);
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
    int pad0[1];
};

template <class T, class L, class S, class N>
class Attribute<ECBase::ECDynArray<T>, L, S, N> : public IAttribute, public ObserverNotification {
public:
    Attribute(const std::vector<void*>& value);
    ~Attribute();
    virtual void* FindMember(unsigned int token);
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
    int pad0[1];
};

class SmartObject;
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >,
                                     NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class SaveLoadProxy : public SmartData::SmartObject {
public:
    SaveLoadProxy();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    void RegisterMessageHandlers();
    virtual int RegisterClass();
    virtual ~SaveLoadProxy();
    static int* StaticClassInfo();
    unsigned char savingAllowed;
    char pad59[3];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> savingEnabled;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> nextManualSlot;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> nextAutoSlot;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> nextQuickSlot;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> nextPostCampaignSlot;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mode;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> strBC;
    char padBC[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> strE4;
    char padE4[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> str10C;
    char pad10C[0x18];
    SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> list134;
    char pad134[0xc];
    SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> list150;
    char pad150[0xc];
    float keyFrameSeconds;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> flag170;
    unsigned char field180;
    unsigned char field181;
};

// FUNCTION: 0x006D2230
SaveLoadProxy::SaveLoadProxy()
    : SmartData::SmartObject(),
      savingEnabled(false),
      nextManualSlot(1),
      nextAutoSlot(1),
      nextQuickSlot(1),
      nextPostCampaignSlot(1),
      mode(0),
      strBC(std::wstring()),
      strE4(std::wstring()),
      str10C(g_emptyString),
      list134(std::vector<void*>(0)),
      list150(std::vector<void*>(0)),
      keyFrameSeconds(0.0),
      flag170(false)
{
    field180 = 0;
    field181 = 0;
    ((ECBase::ECDynArray<SaveFileInfo*>*)reinterpret_cast<Stub*>(&list134)->GetAddress_0xC())->ReserveIfAboveSize(0x1fa);
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >,
                         SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* self = this;
    {
        std::wstring name(L"OpenSlot");
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
        self->AddMember(key, &nextManualSlot);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"SavingEnabled");
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
        self->AddMember(key, &savingEnabled);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Mode");
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
        self->AddMember(key, &mode);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"CurrentHero");
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
        self->AddMember(key, &strBC);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"CurrentHeroDir");
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
        self->AddMember(key, &strE4);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"SaveFileList");
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
        self->AddMember(key, &list134);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"HeroList");
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
        self->AddMember(key, &list150);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"ImportItemIssues");
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
        self->AddMember(key, &flag170);
        self->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"SaveName");
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
        self->AddMember(key, &str10C);
        self->SetMemberName(&name, key);
    }
    if (*StaticClassInfo() == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
    }
}


