#include "GUI/GUITactics.h"
#include "ECBase/ECString.h"
#include <string>
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "GUI/GUIScene.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

namespace SmartData {
class AttrA {
public:
    virtual void* FindMember();
    virtual ~AttrA();
};
}

namespace SmartData {
class AttrB {
public:
    virtual ~AttrB();
    int pad[0x0a];
};
}


// From src/GUI/0x0072DA00_GUI_GUITactics_GUITactics.cpp
// FUNCTION: 0x0072DA00
GUI::GUITactics::GUITactics()
    : GUIScene(L"Tactics", L"Tactics", 3, 8, 0)
{
    showCount = 0;
}

// From src/GUI/0x0072DAC0_GUI_GUITactics_GUITactics.cpp
// FUNCTION: 0x0072DAC0
GUI::GUITactics::~GUITactics()
{
}

// From src/GUI/0x0072DAE0_GUI_GUITactics_OnShow.cpp
// FUNCTION: 0x0072DAE0
void GUI::GUITactics::OnShow()
{
    GUIScene::OnShow();
    showCount = showCount + 1;
}
