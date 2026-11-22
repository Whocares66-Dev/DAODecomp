// Keep the legacy Observer/vector declarations separate from the STL-based observer.
#define Observer LegacyObserver
#define vector LegacyVector
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#undef vector
#undef Observer
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
// The standalone receiver header describes a separate recovered declaration.
#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#undef MessageReceiver
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute;
class NamedMemberLookup { public: virtual void* FindMember(); virtual ~NamedMemberLookup(); };
class InternalStorage { public: virtual ~InternalStorage(); };
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute : public L, public S { public: virtual void* FindMember(); virtual ~Attribute(); int unk8; };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
class PRCGUIShared : public SmartData::SmartObject { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~PRCGUIShared(); };
// FUNCTION: 0x004B28F0
PRCGUIShared::~PRCGUIShared() {}
