#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
// Candidate for 0x006918F0 GameModeDialog::GameModeDialog(const GameModeDialog&).



namespace ECBase { template<class T> class ECDynArray {
public:
    int pad[4];
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
}; }

class Conversation;
class CutscenePlayer;
class FrameBufferEffect;

namespace stdext {
class _Hash {
public:
    int pad[0xc];
    _Hash(const _Hash& other);
    ~_Hash();
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    int pad[2];
    SynchSafePointer(const SynchSafePointer& other);
    ~SynchSafePointer();
};
}

namespace ECBase { template<class K> class ECHashParams {}; template<class K, class V, class P> class ECHashMap : public stdext::_Hash {}; }

class ConversationData {
public:
    char pad[0xe8];
    ConversationData(const ConversationData& other);
    ~ConversationData();
};

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void* message); };
}

namespace Messages { class Observable { public: virtual ~Observable(); virtual void AddObserver(Observer*); }; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class A, class B, class C, class D> class Attribute : public IAttribute, public Messages::Observable { public: virtual void FindMember(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned, IAttribute*, ECBase::ECHashParams<unsigned> >, NamedMemberLookup, InternalStorage, ObserverNotification> {};
}
class GameMode : public SmartData::SmartObject {
public:
    char pad[0x84 - 0x24];
    GameMode(const GameMode& other);
};

class GameModeDialog : public GameMode {
public:
    ConversationData conversationData;
    int speakerId;
    int ownerId;
    int shownLine;
    int pad178[2];
    float camPosX;
    float camPosY;
    float camPosZ;
    float camPosW;
    float camOriX;
    float camOriY;
    float camOriZ;
    float camOriW;
    float savedCameraFov;
    ECBase::ECDynArray<unsigned> offeredReplies;
    bool continueWaitsForClick;
    char pad1B5[3];
    ECBase::ECDynArray<unsigned> deactivatedHostiles;
    Conversation* conversation;
    Conversation* pendingConversation;
    std::wstring conversationName;
    std::wstring soundProjectName;
    CutscenePlayer* lineCutscene;
    bool lineHasCut;
    bool forced;
    char pad20E[2];
    float f210;
    float f214;
    float f218;
    int pad21C;
    float f220;
    float f224;
    float f228;
    float f22C;
    float f230;
    char f234;
    bool wasPaused;
    std::wstring field238;
    int queuedReply;
    float inputLockout;
    ECBase::ECHashMap<unsigned, unsigned, ECBase::ECHashParams<unsigned> > field25C;
    ECBase::ECHashMap<unsigned, unsigned, ECBase::ECHashParams<unsigned> > field28C;
    bool finished;
    bool guiShown;
    bool began;
    int npcLine;
    float lineTimer;
    bool revertAnim;
    bool skipped;
    char pad2CA[2];
    FrameBufferEffect* depthOfFieldEffect;
    float boundsMinX;
    float boundsMinY;
    float boundsMinZ;
    float boundsMinW;
    float boundsMaxX;
    float boundsMaxY;
    float boundsMaxZ;
    float boundsMaxW;
    ECBase::ECDynArray<unsigned> keptCreatures;
    Multithreading::SynchSafePointer field300;
    bool leaving;
    bool lineSkippedOnce;
    char pad30A[2];
    unsigned int skippedCount;
    unsigned int watchedCount;

    GameModeDialog(const GameModeDialog& other);
    virtual void* Clone();
};

// FUNCTION: 0x006918F0
GameModeDialog::GameModeDialog(const GameModeDialog& other)
    : GameMode(other),
      conversationData(other.conversationData),
      speakerId(other.speakerId),
      ownerId(other.ownerId),
      shownLine(other.shownLine),
      camPosX(other.camPosX),
      camPosY(other.camPosY),
      camPosZ(other.camPosZ),
      camOriX(other.camOriX),
      camOriY(other.camOriY),
      camOriZ(other.camOriZ),
      camOriW(other.camOriW),
      savedCameraFov(other.savedCameraFov),
      offeredReplies(other.offeredReplies),
      continueWaitsForClick(other.continueWaitsForClick),
      deactivatedHostiles(other.deactivatedHostiles),
      conversation(other.conversation),
      pendingConversation(other.pendingConversation),
      conversationName(other.conversationName),
      soundProjectName(other.soundProjectName),
      lineCutscene(other.lineCutscene),
      lineHasCut(other.lineHasCut),
      forced(other.forced),
      f210(other.f210),
      f214(other.f214),
      f218(other.f218),
      f220(other.f220),
      f224(other.f224),
      f228(other.f228),
      f22C(other.f22C),
      f230(other.f230),
      f234(other.f234),
      wasPaused(other.wasPaused),
      field238(other.field238),
      queuedReply(other.queuedReply),
      inputLockout(other.inputLockout),
      field25C(other.field25C),
      field28C(other.field28C),
      finished(other.finished),
      guiShown(other.guiShown),
      began(other.began),
      npcLine(other.npcLine),
      lineTimer(other.lineTimer),
      revertAnim(other.revertAnim),
      skipped(other.skipped),
      depthOfFieldEffect(other.depthOfFieldEffect),
      boundsMinX(other.boundsMinX),
      boundsMinY(other.boundsMinY),
      boundsMinZ(other.boundsMinZ),
      boundsMaxX(other.boundsMaxX),
      boundsMaxY(other.boundsMaxY),
      boundsMaxZ(other.boundsMaxZ),
      keptCreatures(other.keptCreatures),
      field300(other.field300),
      leaving(other.leaving),
      lineSkippedOnce(other.lineSkippedOnce),
      skippedCount(other.skippedCount),
      watchedCount(other.watchedCount)
{
}




