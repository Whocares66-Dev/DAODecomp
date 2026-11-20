class CGameObject { public: virtual ~CGameObject(); virtual void vf04(); int pad[5]; };
namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int pad[1]; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class Observable { public: virtual ~Observable(); int pad[13]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); };
}
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class U, class V, class W> class Attribute : public IAttribute, public Messages::Observable { public: virtual void FindMember(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); };
}
class SEffectsHolder { public: virtual ~SEffectsHolder(); virtual void vf04(); int pad[0xF3]; };
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder { public: virtual ~CCObject(); };
class SoundEventInstance { public: ~SoundEventInstance(); };
class ECMemory { public: static void operator_delete(void*); };
class CCVisualEffect : public CCObject { public: virtual ~CCVisualEffect(); void UnloadModel(); unsigned char crustBound; int phase; int placement; int row; unsigned int owner; unsigned int crustTarget; SoundEventInstance* durationSound; };
// FUNCTION: 0x007EA110
CCVisualEffect::~CCVisualEffect() {
    UnloadModel();
    SoundEventInstance* snd = durationSound;
    if (snd != 0) {
        snd->~SoundEventInstance();
        ECMemory::operator_delete(snd);
        durationSound = 0;
    }
}
