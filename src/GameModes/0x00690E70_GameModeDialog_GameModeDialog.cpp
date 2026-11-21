#include <hash_map>
#include <string>
// Constructor initialization order preserves the subobjects and their EH lifetimes.

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};

class Observable {
public:
    virtual void G0();
    virtual void AddObserver(void* o);
    virtual void RemoveObserver(void* o);
    virtual void NotifyObservers(void* m);
    virtual ~Observable();
};
}

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
};
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class M, class L, class S, class N> class Attribute : public IAttribute {
public:
    virtual void FindMember();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    SmartObject();
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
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
    virtual void vf48();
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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    int pad0[(0x58 - 0x24) / 4];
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
namespace Math { struct Vector4f { float x,y,z,w; Vector4f():x(0.0),y(0.0),z(0.0){} }; }
struct Quaternion { float x,y,z,w; Quaternion():x(0.0),y(0.0),z(0.0),w(1.0){} };
namespace std {
template<> class vector<unsigned> { public: vector(unsigned n); ~vector(); int pad[4]; };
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
class GameModeDialog:public GameMode {
public:
 virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~GameModeDialog();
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
      savedCameraFov(90.0f), offeredReplies(0), continueWaitsForClick(false),
      deactivatedHostiles(0), conversation(0), pendingConversation(0),
      lineCutscene(0), lineHasCut(false), forced(false), wasPaused(false),
      queuedReply(-1), finished(false), began(false), npcLine(0), lineTimer(0.0f),
      revertAnim(false), skipped(false), depthOfFieldEffect(0), keptCreatures(0),
      syncPtr(0), leaving(false), lineSkippedOnce(false), skippedCount(0),
      watchedCount(0)
{
 modeNumber=4;
 guiShown=false;
 disablesSaving=1;
 enablesSaving=0;
 InitDepthOfField();
}

