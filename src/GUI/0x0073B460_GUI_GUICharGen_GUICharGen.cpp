namespace std { class wstring { public: wstring(); wstring(const wchar_t*); ~wstring(); int alloc; union { wchar_t* ptr; wchar_t buf[8]; }; unsigned size, capacity; }; }
// The consolidated Observer header's empty vector conflicts with the sized
// vector temporary required here; keep the same proven Observer layout.
namespace std { template<class T> struct vector { vector(unsigned); void _Tidy() throw(); ~vector() { ((vector<void*>*)this)->_Tidy(); } __forceinline void Add(T value) { push_back(value); } void push_back(const T&); int unk0; T* first; T* last; T* end; }; }
namespace ECBase { template<class T> class ECDynArray; }
namespace Messages { class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; }; }
// IPaperdollLister.h calls its unproven pure slot _purecall; RTTI and
// GUICharGen's override identify it as OnPaperdollChanged.
namespace GUI { class IPaperdollLister { public: virtual ~IPaperdollLister(); virtual void OnPaperdollChanged() = 0; }; }
#include "Messages/MessageReceiver.h"
namespace ECBase {
struct ECString : std::wstring { ECString() : std::wstring() {} ECString(const wchar_t* s) : std::wstring(s) {} };
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;

}

namespace GUI {
template<class T> class AppearanceSlider;
class AppearanceSliderGroup;
}

#include "Messages/IObservable.h"
namespace Messages { class Observable : public IObservable { public: virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); int observers; }; }
namespace SmartData {
// IAttribute.h pulls in STL headers incompatible with these stand-ins.
class IAttribute { public: virtual void* FindMember(unsigned int); virtual ~IAttribute(); virtual int HasMember(unsigned int); virtual void AddMember(unsigned int, void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*, unsigned int); };
class TokenStringObserver;
class NamedMemberLookup {};
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification : public Messages::Observable {};

class IndexedPointerMemberLookup {};

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(void* other);
    ~Attribute();
};

template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    int unkC[12];
};

template<>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    Attribute(const bool& value) throw();
    ~Attribute() throw();
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x28 / 4];
    Attribute(void* other);
    ~Attribute();
};

template<>
class Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    Attribute(void* other);
    ~Attribute();
};

template<>
class Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float>*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x1c / 4];
    Attribute(void* other);
    ~Attribute();
};
}

namespace Messages {
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~MessageObserver();
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    char pad[0xc0 - 0x58];
};

class GUICharGenBase : public GUIScene {
public:
    GUICharGenBase(const ECBase::ECString&, int);
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void OnShow();
    virtual void Close();
    int unkC0;
};

class GUIPaperdoll;

class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    GUICharGen();
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUICharGen();
    virtual void OnShow();
    virtual void Close();
    virtual void OnPaperdollChanged();
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrC8;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrD8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrE8;
    GUIPaperdoll* paperdoll110;
    int unk114;
    SmartData::Attribute<ECBase::ECDynArray<AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr118;
    SmartData::Attribute<ECBase::ECDynArray<AppearanceSlider<float>*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr134;
    SmartData::TokenStringObserver* unk150;
};
}



unsigned int Crc32Wide(void*, int);
class LocString { public: LocString(unsigned int); int pad[2]; std::wstring text; int flags; };
namespace GUI { class AppearanceSliderGroup { public: AppearanceSliderGroup(const LocString&); char pad[0x9c]; }; }
namespace SmartData { class TokenManager { public: int pad; Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> names; static TokenManager* Get(); void SetObject(unsigned int, SmartObject*); }; }
// Exact folded getter body lets VC8 common repeated calls across the
// allocations. A declaration alone prevents this optimization.
class Stub { public: __declspec(noinline) void* GetAddress_0xC(); };
void* Stub::GetAddress_0xC() { return (char*)this + 0xc; }
class MessageFactoryRegistry { public: static MessageFactoryRegistry* Get(); template<class T> void RegisterText(const std::wstring&); };
class CharGenResetCreatureMessage;
class CharGenSelectGenderMessage;
class CharGenSelectRaceMessage;
class CharGenSelectClassMessage;
class CharGenSelectSpecializationMessage;
class CharGenSelectBackgroundMessage;
class CharGenStartAppearanceSceneMessage;
class CharGenSelectAppearanceAndSoundSetMessage;
class CharGenSelectNameMessage;
class CharGenUpdateBeardMessage;
class CharGenUploadInfoMessage;
class CharGenSaveInfoMessage;

// FUNCTION: 0x0073B460
GUI::GUICharGen::GUICharGen()
 : GUICharGenBase(ECBase::ECString(L"CharGen"), 0), attrC8(false), attrD8(false), attrE8((void*)&std::wstring()), paperdoll110(0), unk114(-1), attr118((void*)&std::vector<AppearanceSliderGroup*>(0)), attr134((void*)&std::vector<AppearanceSlider<float>*>(0)), unk150(0)
{
    {
        std::wstring s(L"GUICharGen");
        SmartData::TokenManager* manager = SmartData::TokenManager::Get();
        void* data = s.capacity >= 8 ? (void*)s.ptr : (void*)&s.ptr;
        unsigned key = Crc32Wide(data,s.size);
        manager->SetObject(key,this);
        manager->names.SetMemberName(&s,key);
    }
    typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Hash;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* first = &attrC8;
    Hash* base = this;
    {
        std::wstring s(L"ImportEnabled");
        void* data = s.capacity >= 8 ? (void*)s.ptr : (void*)&s.ptr;
        unsigned key = Crc32Wide(data,s.size);
        base->AddMember(key,first);
        base->SetMemberName(&s,key);
    }
    {
        std::wstring s(L"CharCreatorRunning");
        void* data = s.capacity >= 8 ? (void*)s.ptr : (void*)&s.ptr;
        unsigned key = Crc32Wide(data,s.size);
        base->AddMember(key,&attrD8);
        base->SetMemberName(&s,key);
    }
    {
        std::wstring s(L"AppearanceSliderGroups");
        void* data = s.capacity >= 8 ? (void*)s.ptr : (void*)&s.ptr;
        unsigned key = Crc32Wide(data,s.size);
        base->AddMember(key,&attr118);
        base->SetMemberName(&s,key);
    }
    {
        std::wstring s(L"AppearanceSliders");
        void* data = s.capacity >= 8 ? (void*)s.ptr : (void*)&s.ptr;
        unsigned key = Crc32Wide(data,s.size);
        base->AddMember(key,&attr134);
        base->SetMemberName(&s,key);
    }
    {
        std::wstring s(L"TempCharName");
        void* data = s.capacity >= 8 ? (void*)s.ptr : (void*)&s.ptr;
        unsigned key = Crc32Wide(data,s.size);
        base->AddMember(key,&attrE8);
        base->SetMemberName(&s,key);
    }
    { ((std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC())->Add(new GUI::AppearanceSliderGroup(LocString(0x5b7a3))); }
    { ((std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC())->Add(new GUI::AppearanceSliderGroup(LocString(0x5b7a4))); }
    { ((std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC())->Add(new GUI::AppearanceSliderGroup(LocString(0x5b7b0))); }
    { ((std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC())->Add(new GUI::AppearanceSliderGroup(LocString(0x5b7b8))); }
    { ((std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC())->Add(new GUI::AppearanceSliderGroup(LocString(0x5b7c1))); }
    { ((std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC())->Add(new GUI::AppearanceSliderGroup(LocString(0x5b7cb))); }
    { ((std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC())->Add(new GUI::AppearanceSliderGroup(LocString(0x5b7d0))); }
    { ((std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC())->Add(new GUI::AppearanceSliderGroup(LocString(0x5b7da))); }
    { ((std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC())->Add(new GUI::AppearanceSliderGroup(LocString(0x5b7de))); }
    { ((std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC())->Add(new GUI::AppearanceSliderGroup(LocString(0x5b7e6))); }
    {
        std::wstring s(L"CharGenResetCreatureMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenResetCreatureMessage>(s);
    }
    {
        std::wstring s(L"CharGenSelectGenderMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectGenderMessage>(s);
    }
    {
        std::wstring s(L"CharGenSelectRaceMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectRaceMessage>(s);
    }
    {
        std::wstring s(L"CharGenSelectClassMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectClassMessage>(s);
    }
    {
        std::wstring s(L"CharGenSelectSpecializationMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectSpecializationMessage>(s);
    }
    {
        std::wstring s(L"CharGenSelectBackgroundMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectBackgroundMessage>(s);
    }
    {
        std::wstring s(L"CharGenStartAppearanceSceneMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenStartAppearanceSceneMessage>(s);
    }
    {
        std::wstring s(L"CharGenSelectAppearanceAndSoundSetMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectAppearanceAndSoundSetMessage>(s);
    }
    {
        std::wstring s(L"CharGenSelectNameMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectNameMessage>(s);
    }
    {
        std::wstring s(L"CharGenUpdateBeardMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenUpdateBeardMessage>(s);
    }
    {
        std::wstring s(L"CharGenUploadInfoMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenUploadInfoMessage>(s);
    }
    {
        std::wstring s(L"CharGenSaveInfoMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSaveInfoMessage>(s);
    }
}


