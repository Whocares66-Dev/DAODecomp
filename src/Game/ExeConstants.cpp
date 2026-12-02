// Constants the exe keeps in .rdata, loaded from memory by their users: defined in a unit that does not use them.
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
extern const unsigned char DAT_00B59405 = 0x10;
extern const unsigned char DAT_00B59407 = 0x12;

const float CCParty::s_replanSeconds = 0.5f;
const float CCCreature::s_wieldBodyOverlayWeight = 0.05f;
const float CCCreature::s_partyRangeSquared = 2500.0f;
