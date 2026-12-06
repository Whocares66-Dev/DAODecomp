#include "PCH/CorePCH.h"
#include "MapWithDescriptor.h"
#include "LocString.h"
#include "Input.h"
#include "Input/InputNameTable.h"

// FUNCTION: 0x00895EB0
void Input::InputNameTable::RegisterInputName(const int &key, const ECBase::ECString &name)
{
    (void)(entries.find(key) == entries.end());
    entries[key] = name;
    map.map[name] = reinterpret_cast<void *>(key);
}

// FUNCTION: 0x00895F10
void __cdecl Input::RegisterInputNames()
{
    Input::InputNameTable::Get()->RegisterInputName(0, "AccelerateCharacterLateral");
    Input::InputNameTable::Get()->RegisterInputName(1, "AccelerateCharacterForward");
    Input::InputNameTable::Get()->RegisterInputName(2, "MoveCharacterForward");
    Input::InputNameTable::Get()->RegisterInputName(3, "MoveCharacterBackward");
    Input::InputNameTable::Get()->RegisterInputName(4, "MoveCharacterLeft");
    Input::InputNameTable::Get()->RegisterInputName(5, "MoveCharacterRight");
    Input::InputNameTable::Get()->RegisterInputName(6, "LookAndRunForward");
    Input::InputNameTable::Get()->RegisterInputName(7, "ControlCameraYaw");
    Input::InputNameTable::Get()->RegisterInputName(8, "ControlCameraZoom");
    Input::InputNameTable::Get()->RegisterInputName(9, "ControlCameraIncreasePitch");
    Input::InputNameTable::Get()->RegisterInputName(10, "ControlCameraDecreasePitch");
    Input::InputNameTable::Get()->RegisterInputName(11, "CameraControlMode_Yaw");
    Input::InputNameTable::Get()->RegisterInputName(12, "CameraControlMode_Pitch");
    Input::InputNameTable::Get()->RegisterInputName(13, "CameraControlMode_Zoom");
    Input::InputNameTable::Get()->RegisterInputName(14, "CameraControlMode");
    Input::InputNameTable::Get()->RegisterInputName(15, "CameraControlMode_SuppressZoom");
    Input::InputNameTable::Get()->RegisterInputName(16, "CameraPanMode");
    Input::InputNameTable::Get()->RegisterInputName(17, "CameraPanMode_Horizontal");
    Input::InputNameTable::Get()->RegisterInputName(18, "CameraPanMode_Vertical");
    Input::InputNameTable::Get()->RegisterInputName(19, "ControlCameraUp");
    Input::InputNameTable::Get()->RegisterInputName(20, "ControlCameraDown");
    Input::InputNameTable::Get()->RegisterInputName(21, "ControlCameraLeft");
    Input::InputNameTable::Get()->RegisterInputName(22, "ControlCameraRight");
    Input::InputNameTable::Get()->RegisterInputName(23, "ControlCameraZoomIn");
    Input::InputNameTable::Get()->RegisterInputName(24, "ControlCameraZoomOut");
    Input::InputNameTable::Get()->RegisterInputName(25, "FreeLookMode");
    Input::InputNameTable::Get()->RegisterInputName(26, "MoveCameraLeft");
    Input::InputNameTable::Get()->RegisterInputName(27, "MoveCameraRight");
    Input::InputNameTable::Get()->RegisterInputName(28, "FlyCam_Yaw");
    Input::InputNameTable::Get()->RegisterInputName(29, "FlyCam_Pitch");
    Input::InputNameTable::Get()->RegisterInputName(30, "FlyCam_MoveLeft");
    Input::InputNameTable::Get()->RegisterInputName(31, "FlyCam_MoveRight");
    Input::InputNameTable::Get()->RegisterInputName(32, "FlyCam_MoveForward");
    Input::InputNameTable::Get()->RegisterInputName(33, "FlyCam_MoveBackward");
    Input::InputNameTable::Get()->RegisterInputName(34, "FlyCam_MoveFast");
    Input::InputNameTable::Get()->RegisterInputName(35, "FlyCam_MoveSlow");
    Input::InputNameTable::Get()->RegisterInputName(36, "FlyCam_PanMode");
    Input::InputNameTable::Get()->RegisterInputName(37, "FlyCam_DollyMode");
    Input::InputNameTable::Get()->RegisterInputName(38, "FlyCam_LookMode");
    Input::InputNameTable::Get()->RegisterInputName(39, "FlyCam_YawRatio");
    Input::InputNameTable::Get()->RegisterInputName(40, "FlyCam_PitchRatio");
    Input::InputNameTable::Get()->RegisterInputName(41, "FlyCam_PanRatio");
    Input::InputNameTable::Get()->RegisterInputName(42, "FlyCam_ElevateRatio");
    Input::InputNameTable::Get()->RegisterInputName(43, "CursorPosition");
    Input::InputNameTable::Get()->RegisterInputName(44, "ObjectGlowEnabled");
    Input::InputNameTable::Get()->RegisterInputName(45, "DisplayHealthBarFloaties");
    Input::InputNameTable::Get()->RegisterInputName(46, "SelectionModifier");
    Input::InputNameTable::Get()->RegisterInputName(47, "ForceSelfTarget");
    Input::InputNameTable::Get()->RegisterInputName(48, "DragSelect");
    Input::InputNameTable::Get()->RegisterInputName(49, "InclusiveDragSelect");
    Input::InputNameTable::Get()->RegisterInputName(50, "ShowSecondaryInteraction");
    Input::InputNameTable::Get()->RegisterInputName(51, "AnalogScrollValue");
    Input::InputNameTable::Get()->RegisterInputName(52, "ConversationRadialSelectX");
    Input::InputNameTable::Get()->RegisterInputName(53, "ConversationRadialSelectY");
    Input::InputNameTable::Get()->RegisterInputName(0x39, "DisableMovement");
    Input::InputNameTable::Get()->RegisterInputName(0x36, "GUILeftCursorButton");
    Input::InputNameTable::Get()->RegisterInputName(0x37, "GUIMiddleCursorButton");
    Input::InputNameTable::Get()->RegisterInputName(0x38, "GUIRightCursorButton");
    Input::InputNameTable::Get()->RegisterInputName(58, "RadialPartySelectMode");
    Input::InputNameTable::Get()->RegisterInputName(59, "RadialPartySelectX");
    Input::InputNameTable::Get()->RegisterInputName(60, "RadialPartySelectY");
    Input::InputNameTable::Get()->RegisterInputName(61, "RadialTargetMode");
    Input::InputNameTable::Get()->RegisterInputName(62, "RadialTargetingXAxis");
    Input::InputNameTable::Get()->RegisterInputName(63, "RadialTargetingYAxis");
    Input::InputNameTable::Get()->RegisterInputName(64, "SelectionFilterNeutral");
    Input::InputNameTable::Get()->RegisterInputName(65, "SelectionFilterPlayer");
    Input::InputNameTable::Get()->RegisterInputName(66, "SelectionFilterParty");
    Input::InputNameTable::Get()->RegisterInputName(67, "SelectionFilterHostile");
    Input::InputNameTable::Get()->RegisterInputName(68, "SelectionFilterObjects");
    Input::InputNameTable::Get()->RegisterInputName(69, "EnableAutoTarget");
    Input::InputNameTable::Get()->RegisterInputName(70, "LinearAnalogTargetMode");
    Input::InputNameTable::Get()->RegisterInputName(71, "LinearAnalogTargetX");
    Input::InputNameTable::Get()->RegisterInputName(72, "LinearAnalogTargetY");
    Input::InputNameTable::Get()->RegisterInputName(73, "Pre_PerformAction");
    Input::InputNameTable::Get()->RegisterInputName(74, "Pre_PerformAbility");
    Input::InputNameTable::Get()->RegisterInputName(75, "Pre_Selection");
}

// FUNCTION: 0x00AD43C0 `dynamic initializer for 'DAT_00c3baec''
// FUNCTION: 0x00AD8F60 `dynamic atexit destructor for 'DAT_00c3baec''
MapWithDescriptor DAT_00c3baec((LocString()));
// FUNCTION: 0x00AD43F0 `dynamic initializer for 'DAT_00c3bb24''
// FUNCTION: 0x00AD8F70 `dynamic atexit destructor for 'DAT_00c3bb24''
MapWithDescriptor DAT_00c3bb24((LocString()));
// FUNCTION: 0x00AD4420 `dynamic initializer for 'DAT_00c3bb5c''
// FUNCTION: 0x00AD8F80 `dynamic atexit destructor for 'DAT_00c3bb5c''
MapWithDescriptor DAT_00c3bb5c((LocString()));
// FUNCTION: 0x00AD4450 `dynamic initializer for 'DAT_00c3bb94''
// FUNCTION: 0x00AD8F90 `dynamic atexit destructor for 'DAT_00c3bb94''
MapWithDescriptor DAT_00c3bb94((LocString()));
