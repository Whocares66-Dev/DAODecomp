#pragma once
#include "LocString.h"
#include "Map.h"

// The type of the key text map copies (see KeyTexts.h) that these units still
// define under their addresses: DeviceStates.cpp, EclipseGame_Main.cpp,
// CCCreature.cpp, CCObject.cpp, CCArea.cpp, CameraControllerExplore.cpp and
// DragonAgeGUISystem.cpp.
typedef Map<int, LocString> MapWithDescriptor;
