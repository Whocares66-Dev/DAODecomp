namespace std { class wstring { public: int pad[7]; wstring(); ~wstring(); }; }
extern unsigned char DAT_00B59404;
namespace ECBase { template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; }
namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int pad[1]; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int pad[4]; };
class Observable { public: virtual ~Observable(); int pad[13]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); };
}
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void FindMember(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
class CGameObject { public: virtual ~CGameObject(); int pad[5]; };
class EffectsHolder { public: virtual ~EffectsHolder(); };
class SEffectsHolder : public EffectsHolder {};
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public: CCObject(unsigned char kind, int id); virtual ~CCObject(); void SetVisible(unsigned char visible); int pad[(0x440-0x74)/4];
};
class SoundEventInstance;
class CCSoundObject : public CCObject {
public:
    CCSoundObject(int objectId); virtual ~CCSoundObject();
    SoundEventInstance* eventInstance;
    std::wstring sound; std::wstring reverbPreset;
    int pad2[(0x48C - 0x47C) / 4]; float maxDistanceMult;
    int pad3[(0x4A0 - 0x490) / 4];
    unsigned char active, playingAsked, inWorld, occludable, field_0x4a4;
};
// FUNCTION: 0x007C1F10
CCSoundObject::CCSoundObject(int objectId) : CCObject(DAT_00B59404, objectId)
{
    maxDistanceMult = 0.0f;
    eventInstance = 0;
    active = 1;
    playingAsked = 0;
    occludable = 1;
    field_0x4a4 = 0;
    inWorld = 0;
    SetVisible(1);
}
