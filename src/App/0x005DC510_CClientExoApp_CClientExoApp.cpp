#include <xstring>
// VC8 wide-string layout with the executable's out-of-line operations.
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    basic_string();
    basic_string(const wchar_t*);
    basic_string(const basic_string&);
    ~basic_string();
    const wchar_t* c_str() const { return cap >= 8 ? ptr : (const wchar_t*)storage; }
    unsigned size() const { return length; }
    int allocatorStorage;
    union { unsigned storage[4]; wchar_t* ptr; };
    unsigned length, cap;
};
}
#define STDWSTRING_H
#define DAO_IATTRIBUTE_INHERIT_MEMBER_LOOKUP
#include <CKeyboardLCD.h>
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#undef RegisterClass
#undef GetClassInfo
#include "Messages/MessageReceiver.h"

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct IndexedPointerMemberLookup {};
struct NamedMemberLookup {};


}

template<> std::vector<std::wstring>::vector(size_type);
template<> std::vector<unsigned>::vector(size_type);
template<> std::vector<void*>::vector(size_type);
template<> void std::vector<std::wstring>::_Tidy();
template<> void std::vector<unsigned>::_Tidy();
template<> void std::vector<void*>::_Tidy();

unsigned int Crc32Wide(const void* data, int length);

namespace ECBase {
typedef std::wstring ECString;
template<class T> class ECDynArray : public std::vector<void*> {
public:
    explicit ECDynArray(unsigned int n);
    ECDynArray(const ECDynArray& other);
    ~ECDynArray() {}
};
}
class ModuleInfo;

namespace SmartData {
template<class T, class L, class S, class O> class Attribute {
public:
    Attribute(const T& v);
    Attribute(const Attribute& other);
    virtual void vf0();
    ~Attribute();
    char padA[0x1c - 4];
};
template<class L, class S, class O> class Attribute<bool, L, S, O> {
public:
    Attribute(const bool& v) throw();
    ~Attribute();
    virtual void vf0();
    char padA[12];
};
template<class L, class S, class O> class Attribute<std::wstring, L, S, O> {
public:
    Attribute(const std::wstring& v);
    virtual void vf0();
    ~Attribute();
    char padA[0x28 - 4];
};
}

namespace ECBase {
template<class K> struct ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
template<class K, class V, class P, class L, class S, class O>
class Attribute<ECBase::ECHashMap<K,V,P>, L,S,O> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int,void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*,unsigned int);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    int padC[12];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
    SmartObject();
    virtual int RegisterClass();
    virtual void* GetOwner();
    virtual ~SmartObject();
};
}

namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, SmartObject* object);
    int unk0;
    Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> inner4;
};
}

namespace Math {
// Two 16-byte vector members: each initializes x/y/z and leaves its fourth word alone.
struct Vector3 {
    float x, y, z;
    int padC;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
};
struct SineFade {
    float from, to, duration, current, saved, elapsed, fraction;
    bool active;
    SineFade() { fraction = 0.0f; elapsed = 0.0f; duration = 0.0f; saved = 0.0f; active = false; }
}; }

class GUIDialogResultMessage;
class LoadModuleSkipUnauthorizedMessage;

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

class ModuleResourceManager; class ClientAIMaster; class CNetLayer; class CGameObjectArray;
class CCPlayer; namespace EC { class WorldTimer; } class CProjectileManager; class Stub;
class GraphicsDriver; class GameModeController; namespace Pathfinding { class World; }
class SaveGame; class SaveLoadProxy; class ScreenFade; class GuiSystem; class AIMaster;
class GroupHostility; class CClientVirtualMachineCommands; class NameRegistry; class ScriptCommands;

typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> NamedAttributes;

class CClientExoApp : public SmartData::SmartObject {
public:
    static void* StaticClassInfo();
    CClientExoApp();
    CClientExoApp(const CClientExoApp& o);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    SmartData::Attribute<ECBase::ECDynArray<ModuleInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr74;
    int unk9C, unkA0;
    std::wstring str_a4;
    ModuleResourceManager* moduleResourceManager;
    ClientAIMaster* clientAIMaster;
    CNetLayer* netLayer;
    CGameObjectArray* stubObject;
    CCPlayer* player;
    EC::WorldTimer* worldTimer;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> pausedFlag;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> secondPausedFlag;
    int pausedSince, pausedTotal;
    unsigned char worldClocksStopped;
    CProjectileManager* projectileManager;
    Stub* unk108;
    Stub* field10C;
    GraphicsDriver* unk110;
    GameModeController* gameModeController;
    Pathfinding::World* pathfindingWorld;
    CKeyboardLCD keyboard;
    SaveGame* saveGame;
    SaveLoadProxy* saveLoadProxy;
    ScreenFade* screenFade;
    GuiSystem* guiSystem;
    int unk15C;
    int unk160;
    int pad164[3];
    Math::Vector3 unk170;
    Math::Vector3 unk180;
    int unk190;
    int unk194;
    int unk198;
    int unk19C;
    int unk1A0;
    int unk1A4;
    int unk1A8;
    AIMaster* aiMaster;
    GroupHostility* groupHostility;
    int unk1B4;
    int unk1B8;
    int unk1BC;
    int unk1C0;
    int unk1C4;
    int unk1C8;
    int unk1CC;
    int unk1D0;
    int unk1D4;
    int unk1D8;
    CClientVirtualMachineCommands* clientVirtualMachineCommands;
    NameRegistry* field1E0;
    ScriptCommands* scriptCommands;
    int unk1E8;
    std::vector<std::wstring> v1ec;
    int unk1FC, unk200, unk204, unk208, unk20C, conversationParameter;
    unsigned char conversationAmbient;
    std::wstring str218;
    std::wstring str234;
    int unk250, unk254;
    std::vector<std::wstring> v258;
    std::vector<std::wstring> v268;
    std::vector<std::wstring> v278;
    std::vector<std::wstring> v288;
    unsigned char b298, b299;
    std::wstring str29c;
    int moduleId;
    Math::SineFade timeScale;
    std::vector<unsigned> timeScaleHolds;
};

extern int DAT_00B5940C;
// FUNCTION: 0x005DC510
CClientExoApp::CClientExoApp()
    : attr58(ECBase::ECDynArray<ModuleInfo*>(0)), attr74(std::wstring()), unk9C(0), unkA0(0), str_a4(),
      moduleResourceManager(0), clientAIMaster(0), netLayer(0), stubObject(0), player(0), worldTimer(0),
      pausedFlag(false), secondPausedFlag(false),
      pausedSince(0), pausedTotal(0), worldClocksStopped(0),
      projectileManager(0), unk108(0), field10C(0), unk110(0), gameModeController(0), pathfindingWorld(0),
      keyboard(),
      saveGame(0), saveLoadProxy(0), screenFade(0), guiSystem(0), unk15C(1), unk160(0),
      unk170(), unk180(),
      unk190(0), unk194(0), unk198(0), unk19C(0), unk1A0(0), unk1A4(0),
      unk1A8(0), aiMaster(0), groupHostility(0), unk1B4(0), unk1B8(0), unk1BC(0),
      unk1C0(0), unk1C4(0), 
      clientVirtualMachineCommands(0), field1E0(0), scriptCommands(0), unk1E8(0),
      v1ec(0),
      unk1FC(0), unk200(0), unk204(1), unk208(0), unk20C(DAT_00B5940C), conversationParameter(0),
      conversationAmbient(0), str218(), str234(),
      v258(0), v268(0), v278(0), v288(0),
      b298(0), b299(0), str29c(), moduleId(-1),
      timeScaleHolds(0)
{
    {
        std::wstring name(L"CClientExoApp");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int key = Crc32Wide(name.c_str(), name.size());
        tm->SetObject(key, this);
        tm->inner4.SetMemberName(&name, key);
    }
    if (*(int*)StaticClassInfo() == -1) {
        SmartData::SmartObject::RegisterClass();
        CClientExoApp::RegisterMessageHandlers();
    }
    {
        std::wstring n(L"ModuleInfoList");
        unsigned int h = Crc32Wide(n.c_str(), n.size());
        static_cast<NamedAttributes*>(this)->AddMember(h, &attr58);
        static_cast<NamedAttributes*>(this)->SetMemberName(&n, h);
    }
    {
        std::wstring n(L"VersionString");
        unsigned int h = Crc32Wide(n.c_str(), n.size());
        static_cast<NamedAttributes*>(this)->AddMember(h, &attr74);
        static_cast<NamedAttributes*>(this)->SetMemberName(&n, h);
    }
    {
        std::wstring n(L"Paused");
        unsigned int h = Crc32Wide(n.c_str(), n.size());
        static_cast<NamedAttributes*>(this)->AddMember(h, &pausedFlag);
        static_cast<NamedAttributes*>(this)->SetMemberName(&n, h);
    }
    {
        std::wstring n(L"UserPaused");
        unsigned int h = Crc32Wide(n.c_str(), n.size());
        static_cast<NamedAttributes*>(this)->AddMember(h, &secondPausedFlag);
        static_cast<NamedAttributes*>(this)->SetMemberName(&n, h);
    }
    {
        std::wstring n(L"GUIDialogResultMessage");
        MessageFactoryRegistry::Get()->RegisterText<GUIDialogResultMessage>(n);
    }
    {
        std::wstring n(L"LoadModuleSkipUnauthorizedMessage");
        MessageFactoryRegistry::Get()->RegisterText<LoadModuleSkipUnauthorizedMessage>(n);
    }
}
