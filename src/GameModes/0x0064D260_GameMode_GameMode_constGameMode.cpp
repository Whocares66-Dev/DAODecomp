namespace Messages {
class MessageReceiver { public: virtual void GetClassInfo(); virtual void* Clone() = 0; virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*) = 0; virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~MessageObserver(); virtual void OnNotify(void*); };
class Observable { public: virtual void G0(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); virtual ~Observable(); };
}
namespace ECBase { template<class K> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); virtual void HasMember(); };
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class N, class S, class O> class Attribute : public IAttribute { public: virtual void FindMember(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable { public: SmartObject(const SmartObject&); virtual void GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
class CameraRig;
class GameMode : public SmartData::SmartObject {
public:
 GameMode(const GameMode& other);
 virtual void GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~GameMode();
 virtual bool AcceptData(void*); virtual void Enter(); virtual void Leave(int); virtual void Update(); virtual void vf24(); virtual void vf28(); virtual unsigned char IsFinished(); virtual unsigned char IsInterruptible(); virtual void GetLoadKind(); virtual bool SetLoadKind(unsigned short); virtual void OnPausedChanged(bool); virtual bool ShouldShowSelectionRings(); virtual bool ShouldUpdateLod(); virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void vf54(); virtual void UpdateCamera(float); virtual void GetCameraPose(void*,void*); virtual void RetargetCamera(); virtual void* IsInTargetingMode(); virtual void SetLodBandEdges(); virtual void vf6C(); virtual void UpdateCursorShape(float); virtual void UpdateInputContext();
 int pad24[(0x58-0x24)/4]; CameraRig* cameraRig; int modeNumber; unsigned char unk60; int positionBlendFlag; unsigned char disablesSaving, enablesSaving; float unk6C; unsigned enterTime; float idleTime; int lastAxisX, lastAxisY; unsigned char unk80;
};
// FUNCTION: 0x0064D260
GameMode::GameMode(const GameMode& other) : SmartObject(other), cameraRig(other.cameraRig), modeNumber(other.modeNumber), unk60(other.unk60), positionBlendFlag(other.positionBlendFlag), disablesSaving(other.disablesSaving), enablesSaving(other.enablesSaving), unk6C(other.unk6C), enterTime(other.enterTime), idleTime(other.idleTime), lastAxisX(other.lastAxisX), lastAxisY(other.lastAxisY), unk80(other.unk80) {}

