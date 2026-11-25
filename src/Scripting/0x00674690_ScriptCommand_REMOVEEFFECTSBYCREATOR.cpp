#include "ECBase/ECDynArray.h"
#include "CVirtualMachine.h"
#include "CCObject.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "ScriptCommand.h"
template<> std::vector<unsigned int>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
#include "EffectMatcherVector.h"
#include "EffectsHolder.h"

// ECDynArray::At's body (0x005C1770 out of line), inline here
static inline unsigned int* ElementOrDefault(ECBase::ECDynArray<unsigned int>* a, unsigned int i)
{
    if (i < a->InlineSize()) {
        if (!(i < a->InlineSize())) _invalid_parameter_noinfo();
        return &a->RawFirst()[i];
    }
    return &ECBase::ECDynArray<unsigned int>::s_default;
}

// FUNCTION: 0x00674690
int ScriptCommand::REMOVEEFFECTSBYCREATOR(int, int)
{
    int creator;
    int ability;
    if (g_pVirtualMachine->StackPopObject(&creator) == 0)
        return -639;
    ability = 0;
    if (g_pVirtualMachine->StackPopInteger(&ability) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(creator);
    if (obj != 0) {
        ECBase::ECDynArray<unsigned int>* areaVec = 0;
        CCArea* area = g_clientExoApp->GetAreaById(obj->areaId);
        if (area) areaVec = &area->objectIds;
        unsigned i = 0;
        if (areaVec->size() > i) {
            do {
                unsigned* elem = ElementOrDefault(areaVec, i);
                CCObject* o2 = g_clientExoApp->GetObjectById(*elem);
                if (o2 != 0) {
                    EffectMatcherVector matchers((EffectMatcher::Fn)EffectMatcher::CreatorIs, creator, false);

                    if (ability != 0) {
                        EffectMatcher arg;
                        arg.fn = (void*)EffectMatcher::AbilityIs;
                        arg.arg = ability;
                        arg.flag = false;
                        matchers.PushBack(arg);
                    }
                    o2->RemoveMatchingEffects(&matchers, false);
                }
                ++i;
            } while (i < areaVec->size());
        }
    }
    return 0;
}
