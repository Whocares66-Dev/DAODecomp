#include "GUI/GUIScene.h"
#include "GUI/GUICutscene.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
// This vftable inherits both implementations from IAttribute. Keep their header
// signatures, capturing the pure specifiers in class constants with no storage.
#define HasMember(arg) HasMember(arg); static const int hasMemberPureSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/Observer.h"
#include "Messages/Observable.h"



// FUNCTION: 0x00733580
GUI::GUICutscene::~GUICutscene() {}
