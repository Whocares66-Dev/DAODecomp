// Constants the exe keeps in .rdata and loads from memory (defined here, away from their users, so the compiler does
// not fold them).
#include "PCH/GamePCH.h"
#include "CCCreature.h"
#include "CCParty.h"
extern const float DAT_00ADEF18 = 60.0f;
extern const double DAT_00AE7118 = 0.0010000000474974513;
extern const float DAT_00AE7538 = 1.5f;
extern const bool DAT_00AF1111 = true;
extern const float DAT_00B03B08 = 2.5f;
extern const double DAT_00B03BE8 = 1.5;
extern const float DAT_00B0F268 = 1.0f;
extern const double DAT_00B1BD60 = 2.5;
extern const float DAT_00B21168 = 1e-06f;
const float CCParty::s_replanSeconds = 0.5f;
const float CCCreature::s_wieldBodyOverlayWeight = 0.05f;
const float CCCreature::s_partyRangeSquared = 2500.0f;
extern const double DAT_00B0FEE0 = 1.426f;
extern const float DAT_00B0F280 = 1.426f;
extern const double DAT_00B0FED8 = 0.35f;
extern const float DAT_00B0F284 = 0.35f;
extern const float DAT_00B23A50 = 0.75f;
extern const float DAT_00B596AC = 1.0f;
extern const float g_defaultCreatureHeight = 1.75f;
extern const int g_invalidTeamId = -1;
