#include "CharGen.h"
#include "ECBase/ECString.h"
#include "ECResMan/ResMan.h"

namespace CharGen
{
wchar_t *s_rimNames[2] = {L"chargen.rim", L"chargentexturepack.gpu.rim"};
unsigned int s_rimCount = 2;
} // namespace CharGen

// The resource manager's pointer APIs receive a string for the duration of the
// call.
static __forceinline ECBase::ECString *RimNameArgument(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

// FUNCTION: 0x007B1740
void CharGen::PreloadRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i)
    {
        ECResMan::Manager()->LoadRim(RimNameArgument(s_rimNames[i]), false, 0, 0, -1, -1, -1);
    }
}

// FUNCTION: 0x007B17E0
void CharGen::WaitForRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i)
    {
        int state;
        do
        {
            state = ECResMan::Manager()->GetRimLoadState(RimNameArgument(s_rimNames[i]));
        } while (state == 1);
    }
}
