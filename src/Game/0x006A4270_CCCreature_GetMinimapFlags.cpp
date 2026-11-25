#include "CClientExoApp.h"
#include "CCCreature.h"
// Candidate for 0x006A4270 CCCreature::GetMinimapFlags.

extern CClientExoApp* g_clientExoApp;

// The callers' code shows the optimizer saw Get's body (out of line in the exe: 0x0053CC40 / 0x00838210, return the
// value at +0xC); declared without one the register allocation differs.
namespace SmartData {
template<class T, template<class> class L, template<class> class S, class N>
__declspec(noinline) T Attribute<T, L, S, N>::Get() { return this->value; }
}

// FUNCTION: 0x006A4270
int CCCreature::GetMinimapFlags()
{
    int flags = 0;
    unsigned int controlled;
    if (g_clientExoApp == 0)
        controlled = (unsigned int)-1;
    else
        controlled = g_clientExoApp->GetControlledCreatureId();

    flags += (controlled == CGameObject_data.Get()) ? 8 : 0;
    flags += showAsAllyOnMap.Get() ? 4 : 0;
    flags += isInParty.Get() ? 2 : 0;
    flags += isHostile.Get() ? 1 : 0;
    return flags;
}