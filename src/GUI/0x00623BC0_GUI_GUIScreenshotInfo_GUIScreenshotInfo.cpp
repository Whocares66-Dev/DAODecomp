namespace ECBase {
class ECString {};
template <class K, class V, class P> class ECHashMap {};
template <class T> class ECHashParams {};
}

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observedVec[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};

class Observable {
public:
    virtual ~Observable();
};
}

namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember();
    virtual ~IAttribute();
};

class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    Attribute(void* value);
    Attribute(const std::wstring& value);
    __declspec(nothrow) Attribute(const float& value);
    __declspec(nothrow) Attribute(const bool& value);
    virtual ~Attribute();
    virtual void* FindMember();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScreenshotInfo : public SmartData::SmartObject {
public:
    int pad0[(0x58 - sizeof(SmartData::SmartObject))/4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a58; int p58[8];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a80; int p80[8];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> aa8; int pa8[8];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ad0; int pd0[8];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> af8; int pf8[8];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a120; int p120[8];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a148; int p148[8];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a170; int p170[8];
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a198; int p198[2];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1a8; int p1a8[2];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1b8; int p1b8[2];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1c8; int p1c8[2];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1d8;
    GUIScreenshotInfo();
    void Init(const std::wstring* a, const std::wstring* b, const std::wstring* c, const std::wstring* d, const std::wstring* e, const std::wstring* f, const std::wstring* g, const std::wstring* h, bool b1, bool b2, bool b3, bool b4);
    // Keep the initialization scope inline so string storage can be reused.
    __forceinline void InitEmpty() {
    std::wstring s1f = std::wstring(L"");
    std::wstring s20 = std::wstring(L"");
    std::wstring s21 = std::wstring(L"");
    std::wstring s22 = std::wstring(L"");
    std::wstring s23 = std::wstring(L"");
    std::wstring s24 = std::wstring(L"");
    std::wstring s1d = std::wstring(L"");
    std::wstring s1e = std::wstring(L"");
    Init(&s1e, &s1d, &s24, &s23, &s22, &s21, &s20, &s1f, false, false, true, false);
}

    virtual ~GUIScreenshotInfo();
};
}

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> StrAttr;
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> FloatAttr;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolAttr;

// FUNCTION: 0x00623BC0
GUI::GUIScreenshotInfo::GUIScreenshotInfo()
    : a58(std::wstring()), a80(std::wstring()), aa8(std::wstring()), ad0(std::wstring()),
      af8(std::wstring()), a120(std::wstring()), a148(std::wstring()), a170(std::wstring()),
      a198(0.0f), a1a8(false), a1b8(false), a1c8(false), a1d8(false)
{ InitEmpty(); }

