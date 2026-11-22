#pragma optimize("", off)
#define __forceinline __declspec(noinline)
#define throw(...)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
// These two slots use the inherited IAttribute implementations in this binary.
// Retain their verified signatures and expose the out-of-line base implementations.
#define HasMember(...) HasMember(__VA_ARGS__); static const int inheritedHasMember
#define GetMemberId(...) GetMemberId(__VA_ARGS__); static const int inheritedGetMemberId
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef GetMemberId
#undef HasMember
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#undef __forceinline
#pragma optimize("", on)
#undef GetClassInfo
#undef RegisterClass

class PopupLayerName : public std::wstring {
public:
    PopupLayerName(const wchar_t* text) : std::wstring(text) {}
};

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}

namespace SmartData {

class NamedMemberLookup {};
class NoMemberLookup {};
class ObjectIDMemberLookup {};
class InternalStorage {};
class ObserverNotification { public: virtual ~ObserverNotification(); };

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const void* src);
    ~Attribute();
    char pad[sizeof(T) > 8 ? 0x28 : 0x10];
};

template<class L, class S, class N>
class Attribute<int, L, S, N> : public IAttribute, public ObserverNotification {
public:
    Attribute(const int& src);
    ~Attribute();
    virtual void* FindMember(unsigned int);
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual unsigned int GetMemberId(void*);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    int unk8, value;
};

template<class L, class S, class N>
class Attribute<unsigned int, L, S, N> {
public:
    Attribute(const unsigned int& src);
    ~Attribute();
    char pad[0x10];
};
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual ~Attribute();
    virtual void* FindMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);

    virtual void* CreateMemberIterator();
};

}

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned, IAttribute*, ECBase::ECHashParams<unsigned> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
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
    GUIScene(const ECBase::ECString&, const ECBase::ECString&, int, unsigned, unsigned);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotify(void* attribute);
    virtual ~GUIScene();
    char pad[0xc0 - 0x24];
};

class GUIPopupLayer : public GUIScene {
public:
    GUIPopupLayer(const GUIPopupLayer& other);
    GUIPopupLayer();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIPopupLayer();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0c0;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0e8;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0f8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a108;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a130;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a140;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a150;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a178;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1a0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1c8;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1f0;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a200;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a210;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a238;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a260;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a288;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a2b0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a2d8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a300;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a328;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a350;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a360;
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a370;
};
}


template<class L, class S, class N>
SmartData::Attribute<int,L,S,N>::Attribute(const int& src) { value=src; unk8=0; }
template<class L, class S, class N>
SmartData::Attribute<unsigned int,L,S,N>::Attribute(const unsigned int& src) { *(unsigned*)(pad+12)=src; *(int*)(pad+8)=0; }
unsigned int Crc32Wide(const void*, int);
namespace SmartData { class TokenManager { public: static TokenManager* Get(); void SetObject(unsigned, void*); char pad[4]; char inner[4]; }; }
class ScriptDialogResultMessage;
class MessageFactoryRegistry { public: static MessageFactoryRegistry* Get(); template<class T> void RegisterText(const std::wstring&); };


// FUNCTION: 0x00709C30
GUI::GUIPopupLayer::GUIPopupLayer()
 : GUIScene((const ECBase::ECString&)PopupLayerName(L"PopupLayer"), (const ECBase::ECString&)PopupLayerName(L"PopupLayer"), 7, 0, 0x20),
 a0c0(&std::wstring()),
 a0e8(0),
 a0f8(0),
 a108(&std::wstring()),
 a130(0),
 a140(0),
 a150(&std::wstring()),
 a178(&std::wstring()),
 a1a0(&std::wstring()),
 a1c8(&std::wstring()),
 a1f0(0),
 a200(0),
 a210(&std::wstring()),
 a238(&std::wstring()),
 a260(&std::wstring()),
 a288(&std::wstring()),
 a2b0(&std::wstring()),
 a2d8(&std::wstring()),
 a300(&std::wstring()),
 a328(&std::wstring()),
 a350(0),
 a360(0),
 a370((unsigned int)-1)
{
 SmartData::IAttribute* members = this;
 { std::wstring name(L"GUIPopupLayer"); SmartData::TokenManager* tm = SmartData::TokenManager::Get(); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); tm->SetObject(hash, this); reinterpret_cast<SmartData::IAttribute*>(tm->inner)->SetMemberName(&name, hash); }
 { std::wstring name(L"DialogBoxText"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a0c0); members->SetMemberName(&name, hash); }
 { std::wstring name(L"NumButtons"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a0e8); members->SetMemberName(&name, hash); }
 { std::wstring name(L"InputBox"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a0f8); members->SetMemberName(&name, hash); }
 { std::wstring name(L"InputText"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a108); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Filter"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a130); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Checkbox"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a140); members->SetMemberName(&name, hash); }
 { std::wstring name(L"CheckboxText"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a150); members->SetMemberName(&name, hash); }
 { std::wstring name(L"CheckboxControlledAttribute"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a178); members->SetMemberName(&name, hash); }
 { std::wstring name(L"PickerList"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a1a0); members->SetMemberName(&name, hash); }
 { std::wstring name(L"PickerDescriptions"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a1c8); members->SetMemberName(&name, hash); }
 { std::wstring name(L"PickerDefault"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a1f0); members->SetMemberName(&name, hash); }
 { std::wstring name(L"PickerResult"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a200); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Label0"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a210); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Callback0"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a238); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Label1"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a260); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Callback1"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a288); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Label2"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a2b0); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Callback2"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a2d8); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Label3"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a300); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Callback3"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a328); members->SetMemberName(&name, hash); }
 { std::wstring name(L"ItemSplitAmount"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a350); members->SetMemberName(&name, hash); }
 { std::wstring name(L"ItemSplitMax"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a360); members->SetMemberName(&name, hash); }
 { std::wstring name(L"ItemStack"); unsigned hash = Crc32Wide((name._Myres >= 8 ? name.heap : name.buffer), name._Mysize); members->AddMember(hash, &a370); members->SetMemberName(&name, hash); }
 { std::wstring name(L"ScriptDialogResultMessage"); MessageFactoryRegistry::Get()->RegisterText<ScriptDialogResultMessage>(name); }
}

