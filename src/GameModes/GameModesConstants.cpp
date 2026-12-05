// Constants the exe keeps in .rdata and loads from memory (defined here, away from their users, so the compiler does
// not fold them).
#include "PCH/GamePCH.h"
#include "GameModeFlyCam.h"
extern const double DAT_00B1D6A0 = -90.0;
extern const double DAT_00B02CC0 = 90.0;
extern const double DAT_00B1D690 = -0.25;
extern const float g_minPitchDegrees = -90.0f;
const float GameModeFlyCam::s_slowSpeedFactor = 0.03f;
const float GameModeFlyCam::s_fastSpeedFactor = 22.0f;
