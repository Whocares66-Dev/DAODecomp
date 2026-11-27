#include "GUI/GUIScene.h"
#include "GUI/GUICutscene.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#define wstring NativeWString
#include <string>
// Recovered headers contain independent declarations of common dependencies.
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
// These slots have concrete base implementations in this build.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#undef wstring
#include "StdWString.h"




// FUNCTION: 0x007334C0
GUI::GUICutscene::GUICutscene()
    : GUIScene(L"Cutscene", L"Cutscene", 5, 0, 0)
{
}
