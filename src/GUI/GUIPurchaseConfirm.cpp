#include "GUI/GUIPurchaseConfirm.h"
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUIScene.h"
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


// From src/GUI/0x00724610_GUI_GUIPurchaseConfirm_GUIPurchaseConfirm.cpp
// FUNCTION: 0x00724610
GUI::GUIPurchaseConfirm::~GUIPurchaseConfirm()
{
}

// From src/GUI/0x00724C70_GUI_GUIPurchaseConfirm_RegisterMessageHandlers.cpp
// FUNCTION: 0x00724C70
void GUI::GUIPurchaseConfirm::RegisterMessageHandlers()
{
    GUI::GUIPurchaseConfirm* self = (GUI::GUIPurchaseConfirm*)MessageRegistry::Get();
    self->RegisterHandler_ConfirmPurchaseMessage();
    self = (GUI::GUIPurchaseConfirm*)MessageRegistry::Get();
    self->RegisterHandler_CancelPurchaseMessage();
}
