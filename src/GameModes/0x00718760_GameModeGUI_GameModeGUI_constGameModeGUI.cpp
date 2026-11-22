// Candidate for 0x00718760 GameModeGUI::GameModeGUI(const GameModeGUI&).

// The recovered headers embed overlapping dependency declarations.
#define Messages ReceiverDeclarations
#include "Messages/MessageReceiver.h"
#undef Messages
#define Messages ObserverDeclarations
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Messages
#include "Messages/MessageObserver.h"
// These two slots use the concrete base implementations in this build.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer

namespace ECBase {
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
}
namespace SmartData {
struct NamedMemberLookup {};
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N>
class Attribute : public IAttribute {
public:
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
};
template<> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(void* src) throw();
    int pad[4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    SmartObject(const SmartObject& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};

}

class GameMode : public SmartData::SmartObject {
public:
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
    virtual void GameModeSlot48();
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
    int pad0[(0x84 - sizeof(SmartData::SmartObject)) / 4];
};

class GameModeGUI : public GameMode {
public:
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

// FUNCTION: 0x00718760
GameModeGUI::GameModeGUI(const GameModeGUI& other)
    : GameMode(other), closeSceneCompletely((void*)&other.closeSceneCompletely)
{
    wasPaused = other.wasPaused;
    unk95 = other.unk95;
    screen = other.screen;
}

