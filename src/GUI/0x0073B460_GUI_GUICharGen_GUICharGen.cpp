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
#define std ObserverContainers
#define Observer ObserverWithOperations
#define Observable ObserverTarget
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#undef Observable
#undef Observer
#undef std
#define std ObservableContainers
#define Observer ObservableListener
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef Observer
#undef std
#include <windows.h>
#include <xstring>
#pragma optimize("", off)
#define throw(...)
#define __forceinline __declspec(noinline)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#undef __forceinline
#pragma optimize("", on)
#undef GetClassInfo
#undef RegisterClass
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
    virtual void* Clone();
    virtual void* RegisterClass();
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
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    char pad[0xc0 - 0x58];
};

class GUICharGenBase : public GUIScene {
public:
    GUICharGenBase(const std::wstring&, int);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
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
    virtual void* Clone();
    virtual void* RegisterClass();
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
__declspec(noinline) void* Stub::GetAddress_0xC() { return (char*)this + 0xc; }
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
    std::wstring text;
    CharGenSceneName() : text(L"CharGen") {}
};

// FUNCTION: 0x0073B460
GUI::GUICharGen::GUICharGen()
 : GUICharGenBase(CharGenSceneName().text, 0), attrC8(false), attrD8(false), attrE8((void*)&std::wstring()), paperdoll110(0), unk114(-1), attr118((void*)&std::vector<AppearanceSliderGroup*>(0)), attr134((void*)&std::vector<AppearanceSlider<float>*>(0)), unk150(0)
{
    {
        std::wstring s(L"GUICharGen");
        SmartData::TokenManager* manager = SmartData::TokenManager::Get();
        void* data = s._Myres >= 8 ? (void*)s.heap : (void*)s.buffer;
        unsigned key = Crc32Wide(data,s._Mysize);
        manager->SetObject(key,this);
        manager->names.SetMemberName(&s,key);
    }
    typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Hash;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* first = &attrC8;
    Hash* base = this;
    {
        std::wstring s(L"ImportEnabled");
        void* data = s._Myres >= 8 ? (void*)s.heap : (void*)s.buffer;
        unsigned key = Crc32Wide(data,s._Mysize);
        base->AddMember(key,first);
        base->SetMemberName(&s,key);
    }
    {
        std::wstring s(L"CharCreatorRunning");
        void* data = s._Myres >= 8 ? (void*)s.heap : (void*)s.buffer;
        unsigned key = Crc32Wide(data,s._Mysize);
        base->AddMember(key,&attrD8);
        base->SetMemberName(&s,key);
    }
    {
        std::wstring s(L"AppearanceSliderGroups");
        void* data = s._Myres >= 8 ? (void*)s.heap : (void*)s.buffer;
        unsigned key = Crc32Wide(data,s._Mysize);
        base->AddMember(key,&attr118);
        base->SetMemberName(&s,key);
    }
    {
        std::wstring s(L"AppearanceSliders");
        void* data = s._Myres >= 8 ? (void*)s.heap : (void*)s.buffer;
        unsigned key = Crc32Wide(data,s._Mysize);
        base->AddMember(key,&attr134);
        base->SetMemberName(&s,key);
    }
    {
        std::wstring s(L"TempCharName");
        void* data = s._Myres >= 8 ? (void*)s.heap : (void*)s.buffer;
        unsigned key = Crc32Wide(data,s._Mysize);
        base->AddMember(key,&attrE8);
        base->SetMemberName(&s,key);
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


