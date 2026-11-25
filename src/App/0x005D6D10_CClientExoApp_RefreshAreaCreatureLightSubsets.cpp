#include <vector>
#include "ECBase/ECDynArray.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
extern "C" void __cdecl _invalid_parameter_noinfo();




struct CArea { char pad0[0x680]; ECBase::ECDynArray<unsigned> creatures; };


// FUNCTION: 0x005D6D10
void CClientExoApp::RefreshAreaCreatureLightSubsets(CArea* area)
{
    if (area != 0) {
        int count = area->creatures.size();
        for (int i = 0; (unsigned int)i < (unsigned int)count; ++i) {
            CCCreature* c = GetCreatureById(area->creatures[i]);
            if (c != 0) {
                c->UpdateLightSubsetIndex();
            }
        }
    }
}

