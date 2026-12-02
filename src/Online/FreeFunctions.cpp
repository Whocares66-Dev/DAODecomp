// 0x00474710 OnlineFeatures::MapTelemetryCategory moved to src/Online/OnlineFeatures.cpp (SAMEUNIT with
// SendOnlineTelemetry 0x0047D4D0).

// From src/Online/0x00474560_ATL_AtlThrowImpl.cpp
// best attempt, score 4 (0 = match), Claude Haiku: Score 4: 0 of the first 23
// bytes differ; the only difference is an extra int3 at +0x17 (our function is
// 24 bytes, original 23). Body is 'throw hr;' with int param (int gives _TI1H,
// long gives _TI1J, so int is right). Tried: explicit
// _CxxThrowException(&hr,&DAT_00B96CD4) (register eax/ecx differs),
// __declspec(noreturn) on the function and on the callee, long param, inline
// __stdcall (dropped: no call site), a following dummy function (int3 stays).
// Suspect the int3 is MSVC's unreachable filler after the throw that the
// original build omitted; the source shape that avoids it is unknown. Candidate
// for 0x00474560 ATL::AtlThrowImpl. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the
// function.

void __stdcall _CxxThrowException(void *pExceptionObject, void *pThrowInfo);
extern char DAT_00B96CD4;

namespace ATL
{

// FUNCTION: 0x00474560
void __cdecl AtlThrowImpl(int hr)
{
    throw hr;
}

} // namespace ATL

// From src/Online/0x004AC0A0_PRCInstalledContent_PRCInstalledContent.cpp
// best attempt, score 4 (0 = match), matched before an upstream rename: only
// names need updating Standalone headers publish alternate base declarations;
// keep them separate from the complete hierarchy supplied by MessageObserver.h.
#include "PRCInstalledContent.h"

// FUNCTION: 0x004AC0A0
PRCInstalledContent::~PRCInstalledContent()
{
}

// From src/Online/0x0047A700_OnlineFeatures_GetAchievement.cpp
// Candidate for 0x0047A700 OnlineFeatures::GetAchievement.
// From src/Online/0x0047A700_OnlineFeatures_GetAchievement.cpp
// Candidate for 0x0047A700 OnlineFeatures::GetAchievement.
class OnlineFeatures
{
  public:
    class Achievement
    {
      public:
        Achievement();
        Achievement(const Achievement &src);
        ~Achievement();
        char pad[0x124];
    };
    void *GetAchievement(void *out, int index);

  private:
    char pad0[0x6ef0];
    ECBase::ECDynArray<Achievement> achievements;
};

// FUNCTION: 0x0047A700
void *OnlineFeatures::GetAchievement(void *out, int index)
{
    volatile int dead = 0;
    if (index >= 0)
    {
        if (index < (int)achievements.InlineSize())
        {
            void *src = achievements.At(index);
            ((Achievement *)out)->Achievement::Achievement(*(Achievement *)src);
            return out;
        }
    }
    Achievement tmp;
    ((Achievement *)out)->Achievement::Achievement(*(Achievement *)&tmp);
    return out;
}
