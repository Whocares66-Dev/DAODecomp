#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Keep the legacy Observer/vector declarations separate from the STL-based observer.
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)


class PRCGUIShared : public SmartData::SmartObject { public: virtual Messages::ClassInfo* GetClassInfo(); virtual SmartData::SmartObject* Clone(); virtual int RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~PRCGUIShared(); };
// FUNCTION: 0x004B28F0
PRCGUIShared::~PRCGUIShared() {}
