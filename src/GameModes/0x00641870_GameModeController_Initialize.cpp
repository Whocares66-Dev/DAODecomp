// Candidate for 0x00641870 GameModeController::Initialize.

// MessageObserver.h currently carries a separate, incompatible receiver
// declaration. Keep the standalone receiver available under a distinct name.
#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"
#undef MessageReceiver
#include "Messages/MessageObserver.h"
#include <string>

namespace std {
template<> __declspec(noinline) basic_string<wchar_t>::basic_string(const wchar_t*);
template<> __declspec(noinline) basic_string<wchar_t>::~basic_string();
}
class InitializationString : public std::wstring {
public:
    InitializationString(const wchar_t* text) : std::wstring(text) {}
    using std::wstring::_Myptr;
};

// Keep the original stack storage's alignment and security-cookie behavior,
// while constructing an actual standard string in that storage.
class StringStorage {
public:
    StringStorage(const wchar_t* text) { get().InitializationString::InitializationString(text); }
    ~StringStorage() { get().~InitializationString(); }
    InitializationString& get() { return *reinterpret_cast<InitializationString*>(words); }
private:
    unsigned int words[sizeof(std::wstring) / sizeof(unsigned int)];
};

void* operator_new(unsigned int size);
unsigned int Crc32Wide(void* data, int length);

namespace SpellRimSlots { void __cdecl Refresh(); }
namespace Messages {
void __cdecl RegisterFactories();
}

namespace Input {
void __cdecl RegisterInputNames();
void __cdecl RegisterInputMessages();
void __cdecl RegisterActions();
void __cdecl ResetKeys();
void __cdecl LoadKeyBindings();
}

namespace SmartData {

class TokenSub {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void Register(std::wstring* name, unsigned hash);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned hash, void* obj);
    char pad0[4];
    TokenSub sub;
};

class AttrBase {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void AddMember(unsigned hash, void* attr);
    virtual void s4();
    virtual void SetMemberName(std::wstring* name, unsigned hash);
    char pad[0x3c - 4];
};

class SmartObject : public Messages::MessageObserver, public AttrBase {
public:
};

template<class T, class A, class B, class C> class Attribute {
public:
    int pad[4];
};
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
}

class InputMapper {
public:
    static InputMapper* Get();
    void SetDword_0x0(void* p);
};

class GameMode { public: static void* operator new(unsigned s) { return ::operator_new(s); } };
class CameraRig {
public:
    static void* operator new(unsigned s) { return ::operator_new(s); }
    CameraRig();
    void ClearBehaviours();
    char pad[0x120];
};
class CameraControllerExplore {
public:
    static void* operator new(unsigned s) { return ::operator_new(s); }
    CameraControllerExplore(CameraRig* r);
    char pad[0x1d0];
};

class GameModeController;
class GameModeExplore : public GameMode { public: char pad[0x700]; GameModeExplore(GameModeController* c, CameraRig* r); };
class GameModeCombat : public GameMode { public: char pad[0x700]; GameModeCombat(GameModeController* c, CameraRig* r); };
class GameModeDead : public GameMode { public: char pad[0x84]; GameModeDead(GameModeController* c, CameraRig* r); };
class GameModeDialog : public GameMode { public: char pad[0x320]; GameModeDialog(GameModeController* c, CameraRig* r); };
class GameModeCutscene : public GameMode { public: char pad[0xd8]; GameModeCutscene(GameModeController* c, CameraRig* r); };
class GameModeFlyCam : public GameMode { public: char pad[0x84]; GameModeFlyCam(GameModeController* c, CameraRig* r); };
class GameModeFixed : public GameMode { public: char pad[0x84]; GameModeFixed(GameModeController* c, CameraRig* r); };
class GameModeGUI : public GameMode { public: char pad[0x9c]; GameModeGUI(GameModeController* c, CameraRig* r); };
class GameModePregame : public GameMode { public: char pad[0xc8]; GameModePregame(GameModeController* c, CameraRig* r); };
class GameModeLoading : public GameMode { public: char pad[0x160]; GameModeLoading(GameModeController* c, CameraRig* r); };
class GameModeMovie : public GameMode { public: char pad[0x9c]; GameModeMovie(GameModeController* c, CameraRig* r); };
class GameModeCharGen : public GameMode { public: char pad[0x88]; GameModeCharGen(GameModeController* c, CameraRig* r); };
class GameModePartyPicker : public GameMode { public: char pad[0x1b0]; GameModePartyPicker(GameModeController* c, CameraRig* r); };

class GameModeController : public SmartData::SmartObject {
public:
    int Initialize(int startMode);
    void SetGameMode(int mode, int b, int* c);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeController();
    GameMode** modes;
    CameraRig* cameraRig;
    CameraControllerExplore* cameraController;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> currentModeAttribute;
};

// FUNCTION: 0x00641870
int GameModeController::Initialize(int startMode)
{
    SpellRimSlots::Refresh();
    Messages::RegisterFactories();
    Input::RegisterInputNames();
    Input::RegisterInputMessages();
    Input::RegisterActions();
    Input::ResetKeys();
    Input::LoadKeyBindings();
    cameraRig = new CameraRig();
    cameraRig->ClearBehaviours();
    cameraController = new CameraControllerExplore(cameraRig);
    if (modes == 0) {
        modes = (GameMode**)operator_new(0x34);
        for (int i = 0; i < 0x34; i += 4)
            *(int*)((char*)modes + i) = 0;
        modes[0] = new GameModeExplore(this, cameraRig);
        modes[1] = new GameModeCombat(this, cameraRig);
        modes[2] = new GameModeDead(this, cameraRig);
        modes[4] = new GameModeDialog(this, cameraRig);
        modes[5] = new GameModeCutscene(this, cameraRig);
        modes[6] = new GameModeFlyCam(this, cameraRig);
        modes[7] = new GameModeFixed(this, cameraRig);
        modes[3] = new GameModeGUI(this, cameraRig);
        modes[8] = new GameModePregame(this, cameraRig);
        modes[9] = new GameModeLoading(this, cameraRig);
        modes[10] = new GameModeMovie(this, cameraRig);
        modes[11] = new GameModeCharGen(this, cameraRig);
        modes[12] = new GameModePartyPicker(this, cameraRig);
    }
    SetGameMode(0, 0, 0);
    SetGameMode(startMode, 0, 0);
    RegisterClass();
    {
        StringStorage storage(L"GameModeController");
        InitializationString& s = storage.get();
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned hash = Crc32Wide((void*)s._Myptr(), s.size());
        tm->SetObject(hash, this);
        tm->sub.Register(&s, hash);
    }
    {
        StringStorage storage(L"CurrentGameMode");
        InitializationString& s = storage.get();
        SmartData::AttrBase* attr = this;
        unsigned hash = Crc32Wide((void*)s._Myptr(), s.size());
        attr->AddMember(hash, &currentModeAttribute);
        attr->SetMemberName(&s, hash);
    }
    InputMapper::Get()->SetDword_0x0(this);
    return 1;
}
