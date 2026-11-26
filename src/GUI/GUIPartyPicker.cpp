#include "GUI/GUIPartyPicker.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include "SmartData/IAttribute.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

// From src/GUI/0x0072B3F0_GUI_GUIPartyPicker_GUIPartyPicker.cpp
// FUNCTION: 0x0072B3F0
GUI::GUIPartyPicker::GUIPartyPicker()
    : GUIScene(L"PartyPicker", L"PartyPicker", 3, 0, 0)
{
}

// From src/GUI/0x0072B4B0_GUI_GUIPartyPicker_GUIPartyPicker.cpp
// FUNCTION: 0x0072B4B0
GUI::GUIPartyPicker::~GUIPartyPicker()
{
}
