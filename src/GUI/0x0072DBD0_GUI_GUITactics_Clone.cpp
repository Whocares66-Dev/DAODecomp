#include "Messages/MessageObserver.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
// IAttribute.cpp supplies both defaults used in the GUITactics vtable.
// Consume their pure specifiers on constants without adding vtable slots.
#define HasMember(arg) HasMember(arg); static const int hasMemberPadding
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPadding
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

// These headers carry distinct private definitions of the observer and vector types.
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"

#include "Messages/Observable.h"
namespace SmartData {
 

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual ~SmartObject(); };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: GUIScene(const GUIScene&); virtual void OnNotify(void*); int pad0[(0xC0-sizeof(SmartData::SmartObject))/4]; };
class GUITactics : public GUIScene { public: GUITactics(const GUITactics& other) : GUIScene(other) { showCount = other.showCount; } virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass(); virtual ~GUITactics(); unsigned int showCount; };
}
// FUNCTION: 0x0072DBD0
Messages::MessageObserver* GUI::GUITactics::Clone() { return new GUITactics(*this); }



