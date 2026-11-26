#include "GUI/GUIPopupLayer.h"
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef GetClassInfo
#undef RegisterClass
#include "GUI/GUIScene.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObjectIDMemberLookup.h"
#include "SmartData/ObserverNotification.h"

namespace SmartDataStub {
class AttrA {
public:
    virtual ~AttrA();
};
}

namespace SmartDataStub {
class AttrB {
public:
    virtual ~AttrB();
};
}

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};
}


// From src/GUI/0x00709400_GUI_GUIPopupLayer_GUIPopupLayer.cpp
// FUNCTION: 0x00709400
GUI::GUIPopupLayer::~GUIPopupLayer()
{
}

// From src/GUI/0x00709A80_GUI_GUIPopupLayer_Clone.cpp
// FUNCTION: 0x00709A80
SmartData::SmartObject* GUI::GUIPopupLayer::Clone()
{
    return new GUI::GUIPopupLayer(*this);
}

// From src/GUI/0x00709B10_GUI_GUIPopupLayer_RegisterMessageHandlers.cpp
// FUNCTION: 0x00709B10
void GUI::GUIPopupLayer::RegisterMessageHandlers()
{
    GUI::GUIPopupLayer* self = (GUI::GUIPopupLayer*)MessageRegistry::Get();
    self->RegisterHandler_ScriptDialogResultMessage();
}
