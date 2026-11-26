// The standalone base headers declare earlier layouts of the same types.
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/ObserverNotification.h"
namespace SmartData {
class IAttribute;
class NamedMemberLookup { public: virtual void* FindMember(); virtual ~NamedMemberLookup() {} };
class InternalStorage { public: virtual ~InternalStorage() {} int unk4[3]; };

template<class T, class L, class S, class N> class Attribute : public L, public S { public: virtual void* FindMember(); virtual ~Attribute() {} };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass(); virtual ~SmartObject() {} };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: GUIScene(const GUIScene&); virtual void OnShow(); virtual void Close(); virtual void Hide(); virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass(); virtual ~GUIScene(); virtual void OnNotify(void*); char pad1[0x90]; };
class GUIFadeToBlackLoading : public GUIScene { public: GUIFadeToBlackLoading(const GUIFadeToBlackLoading& other) : GUIScene(other) { unkC0 = other.unkC0; } virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~GUIFadeToBlackLoading(); virtual void OnShow(); bool unkC0; };
}
// FUNCTION: 0x00728960
Messages::MessageObserver* GUI::GUIFadeToBlackLoading::Clone() { return new GUIFadeToBlackLoading(*this); }

