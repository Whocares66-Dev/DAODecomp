#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace std { class wstring { public: int pad[7]; wstring(); ~wstring(); }; }
class CGameObject { public: virtual ~CGameObject(); int pad[5]; };
namespace Messages {
class MessageReceiver { public: virtual int* __cdecl GetClassInfo(); int pad; };

class MessageObserver : public MessageReceiver, public Observer { public: virtual int* __cdecl GetClassInfo(); virtual void OnNotify(void*); };
}
namespace ECBase { template<class T> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class U,class V,class W> class Attribute { public: virtual void FindMember(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual int* __cdecl GetClassInfo(); };
}
class EffectsHolder { public: virtual ~EffectsHolder(); int pad[13]; };
class SEffectsHolder : public EffectsHolder {};
class EffectsSub { public: virtual ~EffectsSub(); };
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder, public EffectsSub { public: virtual ~CCObject(); };
class CCTrigger : public CCObject { public: int pad0[(0x510-0x74)/4]; CCTrigger(); virtual ~CCTrigger(); };
class CCTriggerAudioReverb : public CCTrigger { public: std::wstring reverbString; int priority; CCTriggerAudioReverb(); virtual ~CCTriggerAudioReverb(); };
// FUNCTION: 0x0079B340
CCTriggerAudioReverb::CCTriggerAudioReverb() { priority = 0; }
