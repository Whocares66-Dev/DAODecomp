#include "CClientExoApp.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"
#include "CCObject.h"
#include "CCArea.h"

// FUNCTION: 0x0073EFE0
int CCArea::GetAreasOfEffectAffecting(const Math::Vector4f& position, ECBase::ECDynArray<unsigned int>& outIds)
{
    int result = 0;
    for (unsigned int i = 0; i < triggerAndAreaOfEffectIds.InlineSize(); i += 1) {
        if (!outIds.VectorContains(triggerAndAreaOfEffectIds[i])) {
            CCObject* obj = g_clientExoApp->GetObjectById(triggerAndAreaOfEffectIds[i]);
            if (obj != 0) {
                if (obj->ContainsPoint(&position.x) != 0) {
                    result = 1;
                    outIds.push_back(triggerAndAreaOfEffectIds[i]);
                }
            }
        }
    }
    return result;
}
