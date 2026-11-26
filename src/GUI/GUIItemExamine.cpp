#include "GUI/GUIItemExamine.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"

namespace ECBase {
class ECString;
}

namespace Messages {
class AttributeTail { public: virtual void Slot0(); };
}

namespace SmartData {
struct IAttribute;
}


// From src/GUI/0x00720080_GUI_GUIItemExamine_GUIItemExamine.cpp
// FUNCTION: 0x00720080
GUI::GUIItemExamine::~GUIItemExamine() {}

// From src/GUI/0x00720340_GUI_GUIItemExamine_RegisterMessageHandlers.cpp
// FUNCTION: 0x00720340
void GUI::GUIItemExamine::RegisterMessageHandlers()
{
    GUIItemExamine* self = (GUIItemExamine*)MessageRegistry::Get();
    self->RegisterHandler_ShowItemExamineMessage();
}
