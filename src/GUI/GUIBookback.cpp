#include "GUI/GUIBookback.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observable.h"
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
}

namespace SmartData {
class IAttribute;
}

namespace GUI {
class BaseA { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); int a; };
}

namespace GUI {
class BaseB { public: virtual void OnNotify(void* attribute); int b[4]; };
}

namespace GUI {
class BaseD { public: virtual void fd(); int d[0x1f + 8]; };
}


// From src/GUI/0x00717150_GUI_GUIBookback_GUIBookback.cpp
// FUNCTION: 0x00717150
GUI::GUIBookback::~GUIBookback() {}

// From src/GUI/0x00717240_GUI_GUIBookback_GUIBookback_constGUIBookback.cpp
// FUNCTION: 0x00717240
GUI::GUIBookback::GUIBookback(const GUIBookback& other)
    : GUI::GUIScene(other), attr0C0(other.attr0C0), attr0D0(other.attr0D0)
{
}

// From src/GUI/0x007174A0_GUI_GUIBookback_Clone.cpp
// FUNCTION: 0x007174A0
SmartData::SmartObject* GUI::GUIBookback::Clone()
{
    return new GUIBookback(*this);
}

// From src/GUI/0x00717530_GUI_GUIBookback_RegisterMessageHandlers.cpp
// FUNCTION: 0x00717530
void GUI::GUIBookback::RegisterMessageHandlers()
{
    GUIBookback* self = (GUIBookback*)MessageRegistry::Get();
    self->RegisterHandler_ShowBookContentsMessage();
    self = (GUIBookback*)MessageRegistry::Get();
    self->RegisterHandler_ShowBookFrontMessage();
    self = (GUIBookback*)MessageRegistry::Get();
    self->RegisterHandler_HideBookFrontMessage();
    self = (GUIBookback*)MessageRegistry::Get();
    self->RegisterHandler_HideBookBackMessage();
}
