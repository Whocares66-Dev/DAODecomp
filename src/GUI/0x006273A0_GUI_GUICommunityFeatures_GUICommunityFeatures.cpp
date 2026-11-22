namespace ECBase {
struct unk_ptr;
template<class K> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
template<class T> class ECDynArray;
struct ECString;
}

namespace std {
struct wstring {
    int pad0[5];
    unsigned int size;
    unsigned int pad1;
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
    vector(unsigned int);
    vector(const vector& other);
    ~vector() { _Tidy(); }
};
}

namespace ECBase { struct ECString : std::wstring {
    ECString() : std::wstring() {}
    ECString(const wchar_t* s) : std::wstring(s) {}
    void Assign(const wchar_t*);
}; }

namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: ECDynArray(unsigned int n) : std::vector<T>(n) {} void DestroyAll(char); }; }

namespace GUI {
struct GUIScreenshotInfo;
}

namespace SmartData {
class IAttribute { public: virtual void* FindMember(unsigned int); virtual ~IAttribute(); virtual int HasMember(unsigned int); };
struct NamedMemberLookup {};
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct PointerMemberLookup {};
struct IndexedPointerMemberLookup {};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x28 / 4];
    Attribute(const Attribute& other);
    Attribute(const ECBase::ECString&);
    Attribute(const std::wstring&);
    void* GetAddress_0xC();
    ~Attribute();
};

template<>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    Attribute(const Attribute& other);
    ~Attribute();
};

template<>
class Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    Attribute(const Attribute& other) throw();
    Attribute(const int&) throw();
    ~Attribute();
};

template<>
class Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    Attribute(const Attribute& other) throw();
    Attribute(const float&) throw();
    ~Attribute();
};

template<class P>
class Attribute<P*, PointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21(int flag);
    int pad[0xc / 4];
    Attribute(const Attribute& other) throw();
    Attribute(P* const&) throw();
    ~Attribute();
    P* Get();
};

template<>
class Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    Attribute(const Attribute& other);
    Attribute(const std::vector<GUI::GUIScreenshotInfo*>&);
    ~Attribute();
    void* GetAddress_0xC();
};

template<class P>
class Attribute<ECBase::ECDynArray<P*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    Attribute(const Attribute& other);
    Attribute(const std::vector<P*>&);
    ~Attribute();
    void* GetAddress_0xC();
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
    int pad[1];
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
};
}

namespace Messages {
class Observable {
public:
    virtual ~Observable();
    virtual void AddObserver(void*);
    virtual void RemoveObserver(void*);
    virtual void NotifyObservers(void*);
    int pad[0x34 / 4];
};
}

namespace SmartData {
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    GUIScene(const ECBase::ECString&, const ECBase::ECString&, int, unsigned int, unsigned int);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    std::wstring name;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> filename;
    int layer;
    unsigned int behaviourMask;
    unsigned int movieFlags;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cached;
    void* system;
    bool shown;
    bool hiddenKept;
    char field_0xBE;
    char field_0xBF;
};

class GUICommunityFeatures : public GUIScene {
public:
    struct GUIAchievementInfo {
        GUIAchievementInfo();
        virtual void vf0();
        virtual void vf1();
        virtual void vf2();
        virtual void vf3();
        virtual ~GUIAchievementInfo();
        int pad[0x1a4 / 4];
    };
    struct tagFilterData;
    GUICommunityFeatures();
    GUICommunityFeatures(const GUICommunityFeatures& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUICommunityFeatures();
    virtual void OnShow();
    virtual void Close();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0c0;
    SmartData::Attribute<GUICommunityFeatures::GUIAchievementInfo*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0e8;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0f8;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr108;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr118;
    SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr128;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr144;
    SmartData::Attribute<ECBase::ECDynArray<GUICommunityFeatures::tagFilterData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr154;
    int field170;
    int field174;
    std::wstring field178;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr194;
    std::vector<unsigned int> field1bc;
};
}


unsigned int __cdecl Crc32Wide(const wchar_t*, int);
namespace SmartData { class TokenManager { public: class Map { public: virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void SetMemberName(void*, unsigned int); }; int unk0; Map map; static TokenManager* Get(); void SetObject(unsigned int, void*); }; }
class MessageFactoryRegistry { public: static MessageFactoryRegistry* Get(); template<class T> void RegisterText(const std::wstring&); };
class RetrieveAchievementListMessage;
class RetrieveAchievementInfoMessage;
class ClearAchievementStatusMessage;
class RetrieveScreenshotListMessage;
class SelectScreenshotMessage;
class UploadSelectedScreenshotsMessage;
class DeleteSelectedScreenshotsMessage;
class UnselectAllScreenshotsMessage;
class ScreenshotInfoChangedMessage;
class GUICanDeleteSSMessage;
class FilterScreenshotListMessage;
class LoadScreenshotInfoMessage;
__forceinline void RegisterAttribute(SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* object, const std::wstring& name, void* attribute) {
    unsigned id = Crc32Wide((const wchar_t*)(name.pad1 >= 8 ? name.pad0[1] : (int)&name.pad0[1]), name.size);
    object->AddMember(id, attribute);
    object->SetMemberName((void*)&name, id);
}
// FUNCTION: 0x006273A0
GUI::GUICommunityFeatures::GUICommunityFeatures()
 : GUIScene(ECBase::ECString(L"GUICommunityFeatures"), ECBase::ECString(L"GUICommunityFeatures"), 6, 0, 0x22),
 attr0c0(ECBase::ECString(L"")), attr0e8((GUIAchievementInfo*)0), attr0f8(0), attr108(0), attr118(0),
 attr128(std::vector<GUIScreenshotInfo*>(0)), attr144(0.0f), attr154(std::vector<tagFilterData*>(0)),
 field170(-1), field174(0), field178(L""), attr194(std::wstring()), field1bc(0)
{
    { std::wstring objectName(L"GUICommunityFeatures");
    SmartData::TokenManager* manager = SmartData::TokenManager::Get();
    unsigned int token = Crc32Wide((const wchar_t*)((objectName.pad1 >= 8) ? objectName.pad0[1] : (int)&objectName.pad0[1]), objectName.size);
    manager->SetObject(token, this); manager->map.SetMemberName(&objectName, token); }
    { std::wstring name(L"AchievementCount"); RegisterAttribute(this, name, &attr0f8); }
    { std::wstring name(L"AchievementInfo"); RegisterAttribute(this, name, &attr0e8); }
    { std::wstring name(L"AchievementRefresh"); RegisterAttribute(this, name, &attr108); }
    { std::wstring name(L"ScreenshotCount"); RegisterAttribute(this, name, &attr118); }
    { std::wstring name(L"ScreenshotInfo"); RegisterAttribute(this, name, &attr128); }
    { std::wstring name(L"UploadProgressPercentage"); RegisterAttribute(this, name, &attr144); }
    { std::wstring name(L"OnlineDetails"); RegisterAttribute(this, name, &attr0c0); }
    { std::wstring name(L"ScreenshotFilters"); RegisterAttribute(this, name, &attr154); }
    { std::wstring name(L"SecretIcon"); RegisterAttribute(this, name, &attr194); }
    { std::wstring name(L"RetrieveAchievementListMessage"); MessageFactoryRegistry::Get()->RegisterText<RetrieveAchievementListMessage>(name); }
    { std::wstring name(L"RetrieveAchievementInfoMessage"); MessageFactoryRegistry::Get()->RegisterText<RetrieveAchievementInfoMessage>(name); }
    { std::wstring name(L"ClearAchievementStatusMessage"); MessageFactoryRegistry::Get()->RegisterText<ClearAchievementStatusMessage>(name); }
    { std::wstring name(L"RetrieveScreenshotListMessage"); MessageFactoryRegistry::Get()->RegisterText<RetrieveScreenshotListMessage>(name); }
    { std::wstring name(L"SelectScreenshotMessage"); MessageFactoryRegistry::Get()->RegisterText<SelectScreenshotMessage>(name); }
    { std::wstring name(L"UploadSelectedScreenshotsMessage"); MessageFactoryRegistry::Get()->RegisterText<UploadSelectedScreenshotsMessage>(name); }
    { std::wstring name(L"DeleteSelectedScreenshotsMessage"); MessageFactoryRegistry::Get()->RegisterText<DeleteSelectedScreenshotsMessage>(name); }
    { std::wstring name(L"UnselectAllScreenshotsMessage"); MessageFactoryRegistry::Get()->RegisterText<UnselectAllScreenshotsMessage>(name); }
    { std::wstring name(L"ScreenshotInfoChangedMessage"); MessageFactoryRegistry::Get()->RegisterText<ScreenshotInfoChangedMessage>(name); }
    { std::wstring name(L"GUICanDeleteSSMessage"); MessageFactoryRegistry::Get()->RegisterText<GUICanDeleteSSMessage>(name); }
    { std::wstring name(L"FilterScreenshotListMessage"); MessageFactoryRegistry::Get()->RegisterText<FilterScreenshotListMessage>(name); }
    { std::wstring name(L"LoadScreenshotInfoMessage"); MessageFactoryRegistry::Get()->RegisterText<LoadScreenshotInfoMessage>(name); }
    attr0e8.vf21((int)new GUIAchievementInfo());
    ((ECBase::ECString*)attr194.GetAddress_0xC())->Assign(L"SECRET");
}



