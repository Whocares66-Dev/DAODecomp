#include <hash_map>
#include <string>
#include "Quaternion.h"
#include <vector>
namespace std {
template<> vector<unsigned>::vector(size_type);
template<> vector<unsigned>::~vector();
}
#include "Messages/MessageObserver.h"
// These two slots point to concrete IAttribute methods in the dialog's vtable.
// Until the shared header reflects that, retain its declarations and consume
// only their trailing pure-specifiers as static constants (no object storage).
#define HasMember(args) HasMember(args); static const int HasMemberIsPure
#define GetMemberId(args) GetMemberId(args); static const int GetMemberIdIsPure
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

// These independently recovered interfaces overlap MessageObserver.h, with
// incompatible return types and container declarations. Keep their views scoped.
namespace ReceiverHeaderView {
#include "Messages/MessageReceiver.h"
}
namespace ObserverHeaderView {
#include "Messages/Observer.h"
}
// Observable.h also carries a private vector and a minimal Observer view.
#define std ObservableStd
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class M, class L, class S, class N> class Attribute : public IAttribute {
public:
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
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    SmartObject();
    SmartObject(const SmartObject& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}
class GameMode : public SmartData::SmartObject {
public:
    GameMode(int arg1, void* camera);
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
    int pad0[(0x58 - 0x28) / 4];
    void* cameraRig;
    int modeNumber;
    unsigned char field_0x60;
    char pad1[3];
    int positionBlendFlag;
    char disablesSaving;
    unsigned char enablesSaving;
    float field_0x6C;
    unsigned int enterTime;
    float idleTime;
    int axis[2];
    char field_0x80;
};
class GameModeDialog;
class Conversation; class CutscenePlayer;
namespace Renderer { class FrameBufferEffect; }
class ConversationData {
public:
    ConversationData(GameModeDialog*);
    ~ConversationData();
    int pad[0xe8/4];
};
namespace std {
template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string();
}
namespace ECBase {
template<class K,class V,class P> class ECHashMap:public stdext::hash_map<K,V> {
public:
 ECHashMap():unk28(0),unk2C(0){}
 int unk28,unk2C;
};
}
namespace Multithreading { template<class T> class SynchSafePointer { public: SynchSafePointer(void*); ~SynchSafePointer(); int pad[2]; }; }
static __forceinline float InitialPosition(Math::Vector4f& v) {
 v.x=0.0f; v.y=0.0f; v.z=0.0f; return 0.0f;
}
class GameModeDialog:public GameMode {
public:
 virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~GameModeDialog();
 virtual bool AcceptData(void*); virtual void Enter(); virtual void Leave(int); virtual void Update(float); virtual void vf24(); virtual unsigned char IsFinished(); virtual bool ShouldUpdateLod(); virtual void UpdateCursorShape(float); virtual void vf78();
 ConversationData conversationData;
 int speakerId,ownerId,shownLine,unk178,unk17C;
 Math::Vector4f savedCameraPosition;
 Quaternion savedCameraOrientation;
 float savedCameraFov;
 std::vector<unsigned> offeredReplies;
 bool continueWaitsForClick; char unk1B5,unk1B6,unk1B7;
 std::vector<unsigned> deactivatedHostiles;
 Conversation* conversation; Conversation* pendingConversation;
 std::wstring conversationName,soundProjectName;
 CutscenePlayer* lineCutscene;
 bool lineHasCut,forced; char unk20E,unk20F;
 Math::Vector4f unk210;
 Quaternion unk220;
 char unk230,unk231,unk232,unk233,unk234; bool wasPaused; char unk236,unk237;
 std::wstring unk238;
 int queuedReply; float inputLockout;
 ECBase::ECHashMap<unsigned,unsigned,ECBase::ECHashParams<unsigned> > unk25C,unk28C;
 bool finished,guiShown,began; char unk2BF;
 int npcLine; float lineTimer;
 bool revertAnim,skipped; char unk2CA,unk2CB;
 Renderer::FrameBufferEffect* depthOfFieldEffect;
 Math::Vector4f boundsMin,boundsMax;
 std::vector<unsigned> keptCreatures;
 Multithreading::SynchSafePointer<int> syncPtr;
 bool leaving,lineSkippedOnce; char unk30A,unk30B;
 unsigned skippedCount,watchedCount;
 GameModeDialog(int arg1,void* camera);
 void InitDepthOfField();
};
// FUNCTION: 0x00690E70
GameModeDialog::GameModeDialog(int arg1, void* camera)
    : GameMode(arg1, camera), conversationData(this), speakerId(-1),
      savedCameraOrientation(InitialPosition(savedCameraPosition),0,0,1),
      savedCameraFov(90.0f), offeredReplies(0), continueWaitsForClick(false),
      deactivatedHostiles(0), conversation(0), pendingConversation(0),
      lineCutscene(0), lineHasCut(false), forced(false), unk220(InitialPosition(unk210),0,0,1), wasPaused(false),
      queuedReply(-1), finished(false), began(false), npcLine(0), lineTimer(0.0f),
      revertAnim(false), skipped(false), depthOfFieldEffect(0), keptCreatures((InitialPosition(boundsMin), InitialPosition(boundsMax), 0)),
      syncPtr(0), leaving(false), lineSkippedOnce(false), skippedCount(0),
      watchedCount(0)
{
 modeNumber=4;
 guiShown=false;
 disablesSaving=1;
 enablesSaving=0;
 InitDepthOfField();
}
