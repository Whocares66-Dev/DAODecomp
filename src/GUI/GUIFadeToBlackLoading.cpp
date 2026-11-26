#include "GUI/GUIFadeToBlackLoading.h"
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "GUI/GUIScene.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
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
};
}


// From src/GUI/0x00728190_GUI_GUIFadeToBlackLoading_GUIFadeToBlackLoading.cpp
// FUNCTION: 0x00728190
GUI::GUIFadeToBlackLoading::~GUIFadeToBlackLoading()
{
}

// From src/GUI/0x007281C0_GUI_GUIFadeToBlackLoading_OnShow.cpp
// FUNCTION: 0x007281C0
void GUI::GUIFadeToBlackLoading::OnShow()
{
    unkC0 = false;
    GUIScene::OnShow();
}

// From src/GUI/0x00728DB0_GUI_GUIFadeToBlackLoading_RegisterMessageHandlers.cpp
// FUNCTION: 0x00728DB0
void GUI::GUIFadeToBlackLoading::RegisterMessageHandlers()
{
    GUI::GUIFadeToBlackLoading* self = (GUI::GUIFadeToBlackLoading*)MessageRegistry::Get();
    self->RegisterHandler_FadeCompleteMessage();
}
