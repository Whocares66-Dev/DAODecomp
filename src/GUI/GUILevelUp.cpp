#include "GUI/GUILevelUp.h"
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "GUI/GUIScene.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUICharGenBase.h"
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

namespace SmartData {
class IAttribute;
}

namespace SmartData {
class Interface20 {
public:
    virtual void Slot0();
};
}

namespace SmartData {
class Interface1C {
public:
    virtual void Slot0();
};
}


// From src/GUI/0x00733940_GUI_GUILevelUp_GUILevelUp.cpp
// FUNCTION: 0x00733940
GUI::GUILevelUp::~GUILevelUp()
{
}

// From src/GUI/0x00733CB0_GUI_GUILevelUp_GUILevelUp_constGUILevelUp.cpp
// FUNCTION: 0x00733CB0
GUI::GUILevelUp::GUILevelUp(const GUILevelUp& src) : GUICharGenBase(src)
{
}

// From src/GUI/0x00734080_GUI_GUILevelUp_Clone.cpp
// FUNCTION: 0x00734080
SmartData::SmartObject* GUI::GUILevelUp::Clone()
{
    return new GUILevelUp(*this);
}

// From src/GUI/0x007340F0_GUI_GUILevelUp_RegisterMessageHandlers.cpp
// FUNCTION: 0x007340F0
void GUI::GUILevelUp::RegisterMessageHandlers()
{
    GUICharGenBase::RegisterMessageHandlers();
    GUILevelUp* self = (GUILevelUp*)MessageRegistry::Get();
    self->RegisterHandler_CharGenStartMessage();
    self = (GUILevelUp*)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectLevelupClassMessage();
}
