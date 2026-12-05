// Constants the exe keeps in .rdata and loads from memory (defined here, away from their users, so the compiler does
// not fold them).
#include "PCH/GUIPCH.h"
#include "GUI/GUIMain.h"
#include "GUI/GUIPaperdoll.h"
const float GUI::GUIPaperdoll::s_initialCameraPitch = -10.0f;
const float GUI::GUIPaperdoll::s_morphWeightThreshold = 0.001f;
const float GUI::GUIMain::s_defaultMinimapDistance = 36.0f;
extern const float DAT_00B24D94 = 0.13333334f;
