#include "GUI/AppearanceSliderGroup.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/MessageReceiver.h"
#include <vector>
#include "Messages/MessageObserver.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
// The original vtable uses concrete IAttribute defaults for these two slots.
// Preserve their header signatures and ownership while consuming the header's
// pure specifiers as static constants, which occupy no object storage.
#define HasMember(argument) HasMember(argument); static const int HasMemberPureSpecifier
#define GetMemberId(argument) GetMemberId(argument); static const int GetMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
// These headers carry their own legacy vector declarations.
#include "Messages/Observer.h"
#include "Messages/Observable.h"
class TlkString;


// FUNCTION: 0x00738360
GUI::AppearanceSliderGroup::~AppearanceSliderGroup() {}


