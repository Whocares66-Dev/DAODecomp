namespace std { class wstring { public: wstring(); wstring(const wchar_t*); ~wstring(); int unk0; union { wchar_t buf[8]; wchar_t* ptr; }; unsigned len, cap; const wchar_t* data() const { if (cap >= 8) return ptr; return buf; } }; }
namespace SmartData { class IAttribute { public: IAttribute() {} IAttribute(const int&); virtual void FindMember(); virtual ~IAttribute(); virtual int HasMember(unsigned); virtual void AddMember(unsigned, void*); virtual void RemoveMember(); virtual void SetMemberName(void*, unsigned); }; }
namespace ECBase {
struct ECString : std::wstring { ECString() {} ECString(const wchar_t* s) : std::wstring(s) {} };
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
    virtual void FindMember();
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember();
    virtual void SetMemberName(void*, unsigned int);
};

}

#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
namespace Messages {
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void*);
};
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned, IAttribute*, ECBase::ECHashParams<unsigned> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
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
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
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


inline SmartData::IAttribute::IAttribute(const int& src) {
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = static_cast<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this);
    attr->value=src; attr->unk8=0;
}
template<class L, class S, class N>
SmartData::Attribute<int,L,S,N>::Attribute(const int& src) : IAttribute(src) {}
template<class L, class S, class N>
SmartData::Attribute<unsigned int,L,S,N>::Attribute(const unsigned int& src) { *(unsigned*)(pad+12)=src; *(int*)(pad+8)=0; }
unsigned int Crc32Wide(const void*, int);
namespace SmartData { class TokenManager { public: static TokenManager* Get(); void SetObject(unsigned, void*); char pad[4]; IAttribute inner; }; }
class ScriptDialogResultMessage;
class MessageFactoryRegistry { public: static MessageFactoryRegistry* Get(); template<class T> void RegisterText(const std::wstring&); };
// FUNCTION: 0x00709C30
GUI::GUIPopupLayer::GUIPopupLayer()
 : GUIScene(ECBase::ECString(L"PopupLayer"), ECBase::ECString(L"PopupLayer"), 7, 0, 0x20),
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
 { std::wstring name(L"GUIPopupLayer"); SmartData::TokenManager* tm = SmartData::TokenManager::Get(); unsigned hash = Crc32Wide(name.data(), name.len); tm->SetObject(hash, this); tm->inner.SetMemberName(&name, hash); }
 { std::wstring name(L"DialogBoxText"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a0c0); members->SetMemberName(&name, hash); }
 { std::wstring name(L"NumButtons"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a0e8); members->SetMemberName(&name, hash); }
 { std::wstring name(L"InputBox"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a0f8); members->SetMemberName(&name, hash); }
 { std::wstring name(L"InputText"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a108); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Filter"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a130); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Checkbox"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a140); members->SetMemberName(&name, hash); }
 { std::wstring name(L"CheckboxText"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a150); members->SetMemberName(&name, hash); }
 { std::wstring name(L"CheckboxControlledAttribute"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a178); members->SetMemberName(&name, hash); }
 { std::wstring name(L"PickerList"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a1a0); members->SetMemberName(&name, hash); }
 { std::wstring name(L"PickerDescriptions"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a1c8); members->SetMemberName(&name, hash); }
 { std::wstring name(L"PickerDefault"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a1f0); members->SetMemberName(&name, hash); }
 { std::wstring name(L"PickerResult"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a200); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Label0"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a210); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Callback0"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a238); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Label1"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a260); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Callback1"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a288); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Label2"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a2b0); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Callback2"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a2d8); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Label3"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a300); members->SetMemberName(&name, hash); }
 { std::wstring name(L"Callback3"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a328); members->SetMemberName(&name, hash); }
 { std::wstring name(L"ItemSplitAmount"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a350); members->SetMemberName(&name, hash); }
 { std::wstring name(L"ItemSplitMax"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a360); members->SetMemberName(&name, hash); }
 { std::wstring name(L"ItemStack"); unsigned hash = Crc32Wide(name.data(), name.len); members->AddMember(hash, &a370); members->SetMemberName(&name, hash); }
 { std::wstring name(L"ScriptDialogResultMessage"); MessageFactoryRegistry::Get()->RegisterText<ScriptDialogResultMessage>(name); }
}

