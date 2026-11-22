// Candidate for 0x006C61E0 GameModeLoading::GameModeLoading(const GameModeLoading&).

#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// These legacy headers each supply an independent string declaration.
#define wstring ResourcesWString
#define Stub ResourcesStub
#include "Resources.h"  // verified class header (tools/adopt.py)
#undef Stub
#undef wstring
#undef GetClassInfo
#undef RegisterClass
#define wstring ArrivalWString
#include "ArrivalPoint.h"  // verified class header (tools/adopt.py)
#undef wstring
#define wstring LoadingStateWString
#include "GameModeLoadingState.h"  // verified class header (tools/adopt.py)
#undef wstring
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

namespace ECBase {
template<class K> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
}
namespace SmartData {

struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class M, class L, class S, class N>
class Attribute {
public:
    virtual void FindMember();
};
}
typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> VB1c;

class VB20 {
public:
    virtual void vf00();
};

class GameMode : public Messages::MessageObserver, public VB1c, public VB20 {
public:
    GameMode(const GameMode& other);
    char gm0[0x5c - 0x24];
    int modeNumber;
    char gm1[0x68 - 0x60];
    unsigned char disablesSaving;
    unsigned char enablesSaving;
    char gm2[0x84 - 0x6a];
};

class GameModeLoading : public GameMode {
public:
    GameModeLoading(const GameModeLoading& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeLoading();
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update();
    virtual void vf24();
    virtual void vf28();
    virtual bool IsFinished();
    virtual bool IsInterruptible();
    virtual unsigned short GetLoadKind();
    virtual bool SetLoadKind(unsigned short kind);

    unsigned short loadKind;
    char pad0[0x90 - 0x86];
    ArrivalPoint arrivalPoint;
    GameModeLoadingState* state;
    Resources field134;
    int field138;
    int field13c;
    int field140;
    int field144;
    bool interruptible;
    unsigned char field149;
    unsigned char saveFailed;
    bool updateLod;
    int screen;
    int field150;
};

// FUNCTION: 0x006C61E0
GameModeLoading::GameModeLoading(const GameModeLoading& other) : GameMode(other), loadKind(other.loadKind), arrivalPoint(other.arrivalPoint), state(other.state), field134(other.field134)
{
    field138 = other.field138;
    field13c = other.field13c;
    field140 = other.field140;
    field144 = other.field144;
    interruptible = other.interruptible;
    field149 = other.field149;
    saveFailed = other.saveFailed;
    updateLod = other.updateLod;
    screen = other.screen;
    field150 = other.field150;
}
