// The standalone headers describe alternate base declarations. Keep them
// scoped apart from the hierarchy supplied by MessageObserver.h.
namespace StandaloneMessageHeaders {
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"
void* operator_new(unsigned int size);
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute;
class NamedMemberLookup { public: virtual void* FindMember(); virtual ~NamedMemberLookup(); };
class InternalStorage { public: virtual ~InternalStorage(); };
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute : public L, public S { public: virtual void* FindMember(); virtual ~Attribute(); int unk8; };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: SmartObject(const SmartObject&); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); int pad28[(0x58-0x28)/4]; };
}
class PRCGUIShared : public SmartData::SmartObject { public: PRCGUIShared(const PRCGUIShared& src) : SmartObject(src) { flag58 = src.flag58; } virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~PRCGUIShared(); unsigned char flag58; };
// FUNCTION: 0x004B3BF0
void* PRCGUIShared::Clone() { return new PRCGUIShared(*this); }
