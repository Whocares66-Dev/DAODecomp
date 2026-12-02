// The original translation unit of the object 0x00402B30..0x00402CA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SmartData/SmartObject.h"
#include "SmartData/TokenManager.h"

// From src/Data/0x00402B30_SmartData_SmartObject_RegisterClass.cpp
// Inlines StaticClassInfo() and the guarded link in
// MessageObserver::RegisterClass (0x00402A90).
// FUNCTION: 0x00402B30
int SmartData::SmartObject::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        MessageObserverClassInfo();
    }
    return (int)&Messages::MessageReceiver::s_classInfo;
}

#include "IGUISystem.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "Messages/Observer.h"        // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)

Messages::ClassInfo IGUISystem::s_classInfo = {-1, 0};

// From src/GUI/0x00402B90_IGUISystem_Clone.cpp
// FUNCTION: 0x00402B90
SmartData::SmartObject *IGUISystem::Clone()
{
    return new IGUISystem();
}

#include "GUI/GUIScene.h"
#include "FilteredGroupedItemView.h"

// FUNCTION: 0x00402C10
int IGUISystem::RegisterClass()
{
    int *p = (int *)StaticClassIdPtr();
    if (*p == -1)
    {
        return SmartData::SmartObject::RegisterClass();
    }
    return (int)p;
}

// Input::DeviceStates' source file: the event list and the raw input devices
// (DeviceStates.h).
#include <string.h>
#include "Input/DeviceStates.h"
#include "ECInput/RawInputWin32.h"

// From src/Input/0x00402C30_Input_DeviceStates_Get.cpp
// FUNCTION: 0x00402C30
void *Input::DeviceStates::Get()
{
    static Input::DeviceStates s_instance;
    return &s_instance;
}

// the device passed by value into an inline helper: the new expression's result
// and the value InsertAt takes by address share one stack slot (0x0087DC50; a
// named local or a converted temporary gets a second slot)
static __forceinline void InsertDevice(ECBase::ECDynArray<ECInput::IRawInput *> &devices, ECInput::IRawInput *device,
                                       unsigned int index)
{
    devices.InsertAt(device, index);
}
