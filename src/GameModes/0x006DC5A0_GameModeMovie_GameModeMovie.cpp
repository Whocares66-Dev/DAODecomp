// These older header views are isolated because MessageObserver.h also declares
// its base classes, with different class-info and container types.
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
namespace ObserverHeader {
#include "Messages/Observer.h"
}
#include "Messages/MessageObserver.h"
#include <string>

class Stub {
public:
    unsigned char GetByte_0xC() throw();
};

extern char* g_ClientOptions;

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData { class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification; template<class A, class B, class C, class D> class Attribute { public: virtual void FindMember(); }; }
typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttributeBase;

class AttrB {
public:
    virtual ~AttrB();
    int pad0[(0x1c - 4) / 4];
};

class GameMode : public Messages::MessageObserver, public AttributeBase, public AttrB {
public:
    GameMode(int a, int b);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    char pad0[0x5c - 0x3c];
    int modeNumber;
    char pad1[0x68 - 0x60];
    unsigned char disablesSaving;
    unsigned char enablesSaving;
    char pad2[0x84 - 0x6a];
};

class GameModeMovie : public GameMode {
public:
    GameModeMovie(int a, int b);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeMovie();
    bool playing;
    char pad0[0x88 - 0x85];
    std::vector<std::wstring> movieQueue;
    bool returnToStartMenu;
    unsigned char disabled;
};

// FUNCTION: 0x006DC5A0
GameModeMovie::GameModeMovie(int a, int b) : GameMode(a, b), playing(false), movieQueue(0)
{
    returnToStartMenu = false;
    disabled = false;
    disablesSaving = 1;
    enablesSaving = 0;
    modeNumber = 10;
    disabled = ((Stub*)(g_ClientOptions + 0x6c4))->GetByte_0xC();
}
