#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"


class PRCGUIShared : public SmartData::SmartObject { public: PRCGUIShared(const PRCGUIShared& src) : SmartObject(src) { flag58 = src.flag58; } virtual Messages::ClassInfo* GetClassInfo(); virtual SmartData::SmartObject* Clone(); virtual int RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~PRCGUIShared(); unsigned char flag58; };
// FUNCTION: 0x004B3BF0
SmartData::SmartObject* PRCGUIShared::Clone() { return new PRCGUIShared(*this); }
