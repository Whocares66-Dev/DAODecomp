#include "PCH/GamePCH.h"
#include "GameModes.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "CCArea.h"
#include "CCObject.h"
#include "EffectMatcherVector.h"

extern CClientExoApp *g_clientExoApp;

namespace
{

class EffectMatchers : public EffectMatcherVector
{
  public:
    __forceinline EffectMatchers(EffectMatcher::Predicate test, int kind, bool inverted) : EffectMatcherVector(0)
    {
        EffectMatcher matcher(test, kind, inverted);
        push_back(matcher);
    }
};

} // namespace

// FUNCTION: 0x007F2FF0
void __cdecl GameModes::ClearType2EffectVisualsInArea()
{
    CCArea *first = g_clientExoApp->GetModule()->CurrentArea();
    if (first != 0)
    {
        CCArea *area = g_clientExoApp->GetModule()->CurrentArea();
        ECBase::ECDynArray<unsigned int> &ids = area->objectIds;
        for (unsigned int i = 0; i < ids.size(); ++i)
        {
            CCObject *obj = g_clientExoApp->GetObjectById(ids[i]);
            if (obj != 0 && obj->ShouldShowInteractiveEffect())
            {
                EffectMatchers vec(&EffectMatcherVector::TypeIs, 2, false);
                obj->StopEffectVisualsMatching(&vec);
            }
        }
    }
}
