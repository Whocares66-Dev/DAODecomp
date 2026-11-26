#define DAO_GFF_WSTRING_OPERATIONS
#define DAO_GUI_WSTRING_OPERATIONS
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

// Opaque, correctly aligned storage keeps VC8's original temporary frame and
// explicit constructor calls. The live object is always a real ECString;
// construction, destruction and all string access use its public API.
class ScopedECString {
    typedef char StorageSizeCheck[sizeof(ECBase::ECString) % sizeof(unsigned) == 0 ? 1 : -1];
    typedef char StorageAlignmentCheck[__alignof(ECBase::ECString) == __alignof(unsigned) ? 1 : -1];
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
    ScopedECString(const ScopedECString&);
    ScopedECString& operator=(const ScopedECString&);
    __forceinline ECBase::ECString* value() { return reinterpret_cast<ECBase::ECString*>(storage); }
    __forceinline const ECBase::ECString* value() const { return reinterpret_cast<const ECBase::ECString*>(storage); }
public:
    __forceinline ScopedECString(const wchar_t* text) { value()->ECBase::ECString::ECString(text); }
    ScopedECString();
    __forceinline ~ScopedECString() { value()->ECBase::ECString::~ECString(); }
    __forceinline operator const ECBase::ECString&() const { return *value(); }
    __forceinline ECBase::ECString* get() { return value(); }
    __forceinline const wchar_t* c_str() const { return value()->c_str(); }
    __forceinline unsigned size() const { return value()->size(); }
};
namespace std {
template<class P> class vector<P*, allocator<P*> > {
public:
    int pad[4];
    vector(unsigned int);
    vector(const vector&);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
template<> class vector<unsigned int, allocator<unsigned int> > {
public:
    int pad[4];
    vector(unsigned int);
    vector(const vector&);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
#undef GetClassInfo
#undef RegisterClass
namespace ECBase {
template<class T> class ECDynArray;
template<class K> class ECHashParams;
template<class K, class V, class P> class ECHashMap;


}

namespace GUI {
struct GUIScreenshotInfo;
}

namespace SmartData {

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

namespace SmartData {
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual void* CreateMemberIterator();
    int memberLookupStorage[0x30 / 4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject(const SmartObject& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    ECBase::ECString name;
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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void RefreshData();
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
    ECBase::ECString field178;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr194;
    std::vector<unsigned int> field1bc;
};
}


unsigned int __cdecl Crc32Wide(const wchar_t*, int);
namespace SmartData { class TokenManager { public: class Map { public: virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void SetMemberName(void*, unsigned int); }; int unk0; Map map; static TokenManager* Get(); void SetObject(unsigned int, void*); }; }
class MessageFactoryRegistry { public: static MessageFactoryRegistry* Get(); template<class T> void RegisterText(const ECBase::ECString&); };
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
__forceinline void RegisterAttribute(SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* object, const ECBase::ECString& name, void* attribute) {
    unsigned id = Crc32Wide(name.c_str(), name.size());
    object->AddMember(id, attribute);
    object->SetMemberName((void*)&name, id);
}
// FUNCTION: 0x006273A0
GUI::GUICommunityFeatures::GUICommunityFeatures()
 : GUIScene(ScopedECString(L"GUICommunityFeatures"), ScopedECString(L"GUICommunityFeatures"), 6, 0, 0x22),
 attr0c0(ScopedECString(L"")), attr0e8((GUIAchievementInfo*)0), attr0f8(0), attr108(0), attr118(0),
 attr128(std::vector<GUIScreenshotInfo*>(0)), attr144(0.0f), attr154(std::vector<tagFilterData*>(0)),
 field170(-1), field174(0), field178(L""), attr194(ScopedECString()), field1bc(0)
{
    { ScopedECString objectName(L"GUICommunityFeatures");
    SmartData::TokenManager* manager = SmartData::TokenManager::Get();
    unsigned int token = Crc32Wide(objectName.c_str(), objectName.size());
    manager->SetObject(token, this); manager->map.SetMemberName(objectName.get(), token); }
    { ScopedECString name(L"AchievementCount"); RegisterAttribute(this, name, &attr0f8); }
    { ScopedECString name(L"AchievementInfo"); RegisterAttribute(this, name, &attr0e8); }
    { ScopedECString name(L"AchievementRefresh"); RegisterAttribute(this, name, &attr108); }
    { ScopedECString name(L"ScreenshotCount"); RegisterAttribute(this, name, &attr118); }
    { ScopedECString name(L"ScreenshotInfo"); RegisterAttribute(this, name, &attr128); }
    { ScopedECString name(L"UploadProgressPercentage"); RegisterAttribute(this, name, &attr144); }
    { ScopedECString name(L"OnlineDetails"); RegisterAttribute(this, name, &attr0c0); }
    { ScopedECString name(L"ScreenshotFilters"); RegisterAttribute(this, name, &attr154); }
    { ScopedECString name(L"SecretIcon"); RegisterAttribute(this, name, &attr194); }
    { ScopedECString name(L"RetrieveAchievementListMessage"); MessageFactoryRegistry::Get()->RegisterText<RetrieveAchievementListMessage>(name); }
    { ScopedECString name(L"RetrieveAchievementInfoMessage"); MessageFactoryRegistry::Get()->RegisterText<RetrieveAchievementInfoMessage>(name); }
    { ScopedECString name(L"ClearAchievementStatusMessage"); MessageFactoryRegistry::Get()->RegisterText<ClearAchievementStatusMessage>(name); }
    { ScopedECString name(L"RetrieveScreenshotListMessage"); MessageFactoryRegistry::Get()->RegisterText<RetrieveScreenshotListMessage>(name); }
    { ScopedECString name(L"SelectScreenshotMessage"); MessageFactoryRegistry::Get()->RegisterText<SelectScreenshotMessage>(name); }
    { ScopedECString name(L"UploadSelectedScreenshotsMessage"); MessageFactoryRegistry::Get()->RegisterText<UploadSelectedScreenshotsMessage>(name); }
    { ScopedECString name(L"DeleteSelectedScreenshotsMessage"); MessageFactoryRegistry::Get()->RegisterText<DeleteSelectedScreenshotsMessage>(name); }
    { ScopedECString name(L"UnselectAllScreenshotsMessage"); MessageFactoryRegistry::Get()->RegisterText<UnselectAllScreenshotsMessage>(name); }
    { ScopedECString name(L"ScreenshotInfoChangedMessage"); MessageFactoryRegistry::Get()->RegisterText<ScreenshotInfoChangedMessage>(name); }
    { ScopedECString name(L"GUICanDeleteSSMessage"); MessageFactoryRegistry::Get()->RegisterText<GUICanDeleteSSMessage>(name); }
    { ScopedECString name(L"FilterScreenshotListMessage"); MessageFactoryRegistry::Get()->RegisterText<FilterScreenshotListMessage>(name); }
    { ScopedECString name(L"LoadScreenshotInfoMessage"); MessageFactoryRegistry::Get()->RegisterText<LoadScreenshotInfoMessage>(name); }
    attr0e8.vf21((int)new GUIAchievementInfo());
    ((ECBase::ECString*)attr194.GetAddress_0xC())->Assign(L"SECRET");
}


// Same empty constructor body as Core/ECString.cpp, visible for this adapter.
__forceinline ECBase::ECString::ECString() {}
// Preserve the out-of-line empty constructor and its caller's EH state. With
// global optimization enabled VC8 removes the original state transition.
#pragma optimize("g", off)
ScopedECString::ScopedECString() { value()->ECBase::ECString::ECString(); }
#pragma optimize("g", on)
