#include "GameModes.h"
#include "CameraControllerExplore.h"
#include "GameModeController.h"
#include "CClientExoApp.h"
#include "EffectMatcherVector.h"
#include "CCObject.h"
#include "CCArea.h"
#include "CCModule.h"

template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template <> void std::vector<void *>::_Tidy() throw();

namespace
{

class EffectMatchers : public EffectMatcherVector
{
  public:
    __forceinline EffectMatchers(EffectMatcher::Predicate test, int kind, bool inverted) : EffectMatcherVector(0)
    {
        const EffectMatcher matcher(test, kind, inverted);
        PushBack(matcher);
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
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int> &ids = area->objectIds;
        if (ids.size() > 0)
        {
            do
            {
                CCObject *obj = g_clientExoApp->GetObjectById(ids[i]);
                if (obj != 0 && obj->ShouldShowInteractiveEffect())
                {
                    EffectMatchers vec(&EffectMatcher::TypeIs, 2, false);
                    obj->StopEffectVisualsMatching(&vec);
                }
                ++i;
            } while (i < ids.size());
        }
    }
}
