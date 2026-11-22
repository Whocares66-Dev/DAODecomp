// Candidate for 0x00719080 GameModeGUI::GameModeGUI(int, bool).

// These standalone headers reconstruct overlapping views of the messaging types.
namespace ReceiverObserverDeclarations {
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
}
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
namespace ObservableDeclarations {
#include "Messages/Observable.h"
}
namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

// Use word-aligned storage for the engine string temporaries.
struct WideStringStorage { void* address; };
inline void* operator new(size_t, WideStringStorage slot) throw() { return slot.address; }
class ScopedWideString {
    unsigned int storage[sizeof(std::wstring) / sizeof(unsigned int)];
public:
    explicit __forceinline ScopedWideString(const wchar_t* text) { WideStringStorage slot = { storage }; new (slot) std::wstring(text); }
    __forceinline ~ScopedWideString() { get().~basic_string(); }
    __forceinline std::wstring& get() { return *reinterpret_cast<std::wstring*>(storage); }
};

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

unsigned int __cdecl Crc32Wide(void* data, int length);

class FindAbilityChainsMessage;
class AreaTransitionMessage;

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual int IAttribute::HasMember(unsigned int id);
    virtual unsigned int IAttribute::GetMemberId(void* name);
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
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public ObservableDeclarations::Messages::Observable {
public:
    SmartObject(const SmartObject& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(void* src);
    ~Attribute();
    int pad[4];
};
}

class GameMode : public SmartData::SmartObject {
public:
    GameMode(int a, int b);
    GameMode(const GameMode& other);
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf24();
    virtual void vf28();
    virtual unsigned char IsFinished();
    virtual unsigned char IsInterruptible();
    virtual void GetLoadKind();
    virtual bool SetLoadKind(unsigned short kind);
    virtual void OnPausedChanged(bool paused);
    virtual bool ShouldShowSelectionRings();
    virtual bool ShouldUpdateLod();
    virtual void GameModeVf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void UpdateCamera(float dt);
    virtual void GetCameraPose(void* outPosition, void* outOrientation);
    virtual void RetargetCamera();
    virtual void* IsInTargetingMode();
    virtual void SetLodBandEdges();
    virtual void vf6C();
    virtual void UpdateCursorShape(float dt);
    virtual void UpdateInputContext();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    int pad0[(0x5c - 0x28) / 4];
    int modeNumber;
    int pad1[(0x84 - 0x60) / 4];
};

class GameModeGUI : public GameMode {
public:
    GameModeGUI(int a, int b);
    GameModeGUI(const GameModeGUI& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeGUI();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual unsigned char IsFinished();
    virtual unsigned char IsInterruptible();
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> closeSceneCompletely;
    bool wasPaused;
    unsigned char unk95;
    int screen;
};

__forceinline void* ClearFlagAddress(int& b)
{
    *(bool*)&b = false;
    return &b;
}

// FUNCTION: 0x00719080
GameModeGUI::GameModeGUI(int a, int b)
    : GameMode(a, b), closeSceneCompletely(ClearFlagAddress(b))
{
    unsigned int key;
    wasPaused = false;
    unk95 = 1;
    screen = -1;
    modeNumber = 3;
    { ScopedWideString name(L"FindAbilityChainsMessage"); MessageFactoryRegistry::Get()->RegisterText<FindAbilityChainsMessage>(name.get()); }
    { ScopedWideString name(L"AreaTransitionMessage"); MessageFactoryRegistry::Get()->RegisterText<AreaTransitionMessage>(name.get()); }
    {
        ScopedWideString name(L"CloseSceneCompletely");
        void* p = (void*)name.get().c_str();
        key = Crc32Wide(p, name.get().size());
        ((SmartData::IAttribute*)this)->AddMember(key, &closeSceneCompletely);
        ((SmartData::IAttribute*)this)->SetMemberName(&name.get(), key);
    }
}
