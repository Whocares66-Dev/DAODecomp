#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"

typedef StringMap<Math::VectorUA4f, ECBase::ECString> UserParamMap;

// FUNCTION: 0x005413E0
void GraphicsStructures::ObjectNodeEmitter::SetUserParameters(void* userParameterMap)
{
    ECBase::ECString key;
    ECBase::ECString* src = &emitterBlueprint->wsD;
    key = *src;
    if (key.length() > 0) {
        UserParamMap* m = static_cast<UserParamMap*>(userParameterMap);
        UserParamMap::ConstCursor copy = m->FUN_004C5BF0(key);
        if (copy.second) {
            Graphics::MaterialObjectInstance* instance = materialInstance;
            if (!instance)
                return;
            materialInstance->SetParameter(L"mml_vUserColorMultiplier", m->GetValueOrDefault(copy), false);
        }
    }
}
