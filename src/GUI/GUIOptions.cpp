#include "GUI/GUIOptions.h"
#include "ECBase/ECString.h"
#include <string>
#include "Messages/MessageObserver.h"
#define HasMember(arg) HasMember(arg); static const int hasMemberPureSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "CClientOptions.h"
#include "SmartData/SmartObject.h"
#include <vector>
#include <list>
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "GUI/GUIScene.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
}

extern CClientOptions* g_ClientOptions;


// From src/GUI/0x0072EA80_GUI_GUIOptions_GUIOptions.cpp
// FUNCTION: 0x0072EA80
GUI::GUIOptions::GUIOptions()
    : GUIScene(L"Options", L"OptionsMenu", 6, 0, 0)
{
}

// From src/GUI/0x0072EB40_GUI_GUIOptions_GUIOptions.cpp
// FUNCTION: 0x0072EB40
GUI::GUIOptions::~GUIOptions()
{
}

// From src/GUI/0x0072EBE0_GUI_GUIOptions_OnShow.cpp
// FUNCTION: 0x0072EBE0
void GUI::GUIOptions::OnShow()
{
    g_ClientOptions->CopyToSaved(true);
    GUI::GUIScene::OnShow();
}

// From src/GUI/0x0072EC00_GUI_GUIOptions_Close.cpp
// FUNCTION: 0x0072EC00
void GUI::GUIOptions::Close()
{
    g_ClientOptions->RevertAll();
    GUI::GUIScene::Close();
}
