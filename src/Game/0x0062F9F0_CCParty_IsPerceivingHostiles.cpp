#include <vector>
#include "ECBase/ECDynArray.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CCParty.h"
extern "C" void __cdecl _invalid_parameter_noinfo();


extern CClientExoApp* g_clientExoApp;
// FUNCTION: 0x0062F9F0
bool CCParty::IsPerceivingHostiles()
{
 bool found = false;
 for (unsigned i = 0; i < activePartyIds.size(); ++i) {
  CCCreature* creature = g_clientExoApp->GetCreatureById(activePartyIds[i]);
  if (creature && creature->IsPerceivingHostiles()) { found = true; break; }
 }
 return found;
}
