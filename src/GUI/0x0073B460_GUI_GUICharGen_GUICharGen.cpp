// FLAGS: /O2 /Ob1 /Oy /GS /EHs /Gy /GF /MT /GR
// This unit was built /EHs, not the game's /EHsc: only so is the string allocator's free (operator delete)
// treated as able to throw, which the original's unwind states show (2487 bytes differ under /EHsc, 0 here).
namespace ECBase { template<class T> class ECDynArray; }
// RTTI identifies the lister's unnamed second slot.
#define _purecall OnPaperdollChanged
#include "GUI/IPaperdollLister.h"  // verified class header (tools/adopt.py)
#undef _purecall
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
// The CharGen hash attribute inherits the concrete IAttribute entries at
// 00407230 and 00406000. Keep the header's signatures and slot order;
// bind its provisional pure specifiers to constants (no instance data).
#include <hash_map>
#define HasMember(arg) HasMember(arg); static const int HasMemberPureMarker
#define GetMemberId(arg) GetMemberId(arg); static const int GetMemberIdPureMarker
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef GetMemberId
#undef HasMember
// Isolate the auxiliary declarations shared by the legacy observer headers.
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include <xstring>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef GetClassInfo
#undef RegisterClass
// Same default construction as Core/ECString.cpp; inline it into the storage
// owner's out-of-line constructor to retain the folded constructor call.
__forceinline ECBase::ECString::ECString() {}

// Keep stack storage opaque to VC8 /GS while giving the real string its lifetime.
class CharGenString {
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
public:
    __forceinline ECBase::ECString& get() { return *reinterpret_cast<ECBase::ECString*>(storage); }
    __declspec(noinline) CharGenString();
    __forceinline CharGenString(const wchar_t* value) { get().ECBase::ECString::ECString(value); }
    __forceinline ~CharGenString() { get().ECBase::ECString::~ECString(); }
};

// Emit the default constructor out of line so its returned this pointer is
// passed directly to Attribute, as in the original constructor.
__declspec(noinline) CharGenString::CharGenString() {
    get().ECBase::ECString::ECString();
}

namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;

}

namespace GUI {
template<class T> class AppearanceSlider;
class AppearanceSliderGroup;
}

namespace SmartData {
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
    virtual ~Attribute();
    virtual void* FindMember(unsigned int token);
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

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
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
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    char pad[0xc0 - 0x58];
};

class GUICharGenBase : public GUIScene {
public:
    GUICharGenBase(const ECBase::ECString&, int);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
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
class LocString { public: LocString(unsigned int); int pad[2]; CharGenString text; int flags; };
namespace GUI { class AppearanceSliderGroup { public: AppearanceSliderGroup(const LocString&); char pad[0x9c]; }; }
namespace SmartData { class TokenManager { public: int pad; Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> names; static TokenManager* Get(); void SetObject(unsigned int, SmartObject*); }; }
// Exact folded getter body lets VC8 common repeated calls across the
// allocations. A declaration alone prevents this optimization.
__declspec(noinline) void* Stub::GetAddress_0xC() { return (char*)this + 0xc; }
class MessageFactoryRegistry { public: static MessageFactoryRegistry* Get(); template<class T> void RegisterText(const ECBase::ECString&); };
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

namespace std {
template<> vector<GUI::AppearanceSliderGroup*>::vector(size_type);
template<> vector<GUI::AppearanceSlider<float>*>::vector(size_type);
template<> void vector<GUI::AppearanceSliderGroup*>::_Tidy();
template<> void vector<GUI::AppearanceSlider<float>*>::_Tidy();
template<> void vector<GUI::AppearanceSliderGroup*>::push_back(GUI::AppearanceSliderGroup* const&);
}
template<class T>
__forceinline void Add(std::vector<T>& items, T value) { items.push_back(value); }

struct CharGenSceneName {
    CharGenString text;
    CharGenSceneName() : text(L"CharGen") {}
};

// FUNCTION: 0x0073B460
GUI::GUICharGen::GUICharGen()
 : GUICharGenBase(CharGenSceneName().text.get(), 0), attrC8(false), attrD8(false), attrE8((void*)&CharGenString()), paperdoll110(0), unk114(-1), attr118((void*)&std::vector<AppearanceSliderGroup*>(0)), attr134((void*)&std::vector<AppearanceSlider<float>*>(0)), unk150(0)
{
    {
        CharGenString s(L"GUICharGen");
        SmartData::TokenManager* manager = SmartData::TokenManager::Get();
        void* data = (void*)s.get().c_str();
        unsigned key = Crc32Wide(data,s.get().size());
        manager->SetObject(key,this);
        manager->names.SetMemberName(&s.get(),key);
    }
    typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Hash;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* first = &attrC8;
    Hash* base = this;
    {
        CharGenString s(L"ImportEnabled");
        void* data = (void*)s.get().c_str();
        unsigned key = Crc32Wide(data,s.get().size());
        base->AddMember(key,first);
        base->SetMemberName(&s.get(),key);
    }
    {
        CharGenString s(L"CharCreatorRunning");
        void* data = (void*)s.get().c_str();
        unsigned key = Crc32Wide(data,s.get().size());
        base->AddMember(key,&attrD8);
        base->SetMemberName(&s.get(),key);
    }
    {
        CharGenString s(L"AppearanceSliderGroups");
        void* data = (void*)s.get().c_str();
        unsigned key = Crc32Wide(data,s.get().size());
        base->AddMember(key,&attr118);
        base->SetMemberName(&s.get(),key);
    }
    {
        CharGenString s(L"AppearanceSliders");
        void* data = (void*)s.get().c_str();
        unsigned key = Crc32Wide(data,s.get().size());
        base->AddMember(key,&attr134);
        base->SetMemberName(&s.get(),key);
    }
    {
        CharGenString s(L"TempCharName");
        void* data = (void*)s.get().c_str();
        unsigned key = Crc32Wide(data,s.get().size());
        base->AddMember(key,&attrE8);
        base->SetMemberName(&s.get(),key);
    }
    { Add(*(std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC(), new GUI::AppearanceSliderGroup(LocString(0x5b7a3))); }
    { Add(*(std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC(), new GUI::AppearanceSliderGroup(LocString(0x5b7a4))); }
    { Add(*(std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC(), new GUI::AppearanceSliderGroup(LocString(0x5b7b0))); }
    { Add(*(std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC(), new GUI::AppearanceSliderGroup(LocString(0x5b7b8))); }
    { Add(*(std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC(), new GUI::AppearanceSliderGroup(LocString(0x5b7c1))); }
    { Add(*(std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC(), new GUI::AppearanceSliderGroup(LocString(0x5b7cb))); }
    { Add(*(std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC(), new GUI::AppearanceSliderGroup(LocString(0x5b7d0))); }
    { Add(*(std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC(), new GUI::AppearanceSliderGroup(LocString(0x5b7da))); }
    { Add(*(std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC(), new GUI::AppearanceSliderGroup(LocString(0x5b7de))); }
    { Add(*(std::vector<GUI::AppearanceSliderGroup*>*)((Stub*)&attr118)->GetAddress_0xC(), new GUI::AppearanceSliderGroup(LocString(0x5b7e6))); }
    {
        CharGenString s(L"CharGenResetCreatureMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenResetCreatureMessage>(s.get());
    }
    {
        CharGenString s(L"CharGenSelectGenderMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectGenderMessage>(s.get());
    }
    {
        CharGenString s(L"CharGenSelectRaceMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectRaceMessage>(s.get());
    }
    {
        CharGenString s(L"CharGenSelectClassMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectClassMessage>(s.get());
    }
    {
        CharGenString s(L"CharGenSelectSpecializationMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectSpecializationMessage>(s.get());
    }
    {
        CharGenString s(L"CharGenSelectBackgroundMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectBackgroundMessage>(s.get());
    }
    {
        CharGenString s(L"CharGenStartAppearanceSceneMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenStartAppearanceSceneMessage>(s.get());
    }
    {
        CharGenString s(L"CharGenSelectAppearanceAndSoundSetMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectAppearanceAndSoundSetMessage>(s.get());
    }
    {
        CharGenString s(L"CharGenSelectNameMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectNameMessage>(s.get());
    }
    {
        CharGenString s(L"CharGenUpdateBeardMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenUpdateBeardMessage>(s.get());
    }
    {
        CharGenString s(L"CharGenUploadInfoMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenUploadInfoMessage>(s.get());
    }
    {
        CharGenString s(L"CharGenSaveInfoMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSaveInfoMessage>(s.get());
    }
}


