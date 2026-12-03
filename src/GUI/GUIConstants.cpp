// Constants the exe keeps in .rdata and loads from memory (defined here, away from their users, so the compiler does not fold them).
#include "GUI/GUIPaperdoll.h"
const float GUI::GUIPaperdoll::s_initialCameraPitch = -10.0f;
const float GUI::GUIPaperdoll::s_morphWeightThreshold = 0.001f;
