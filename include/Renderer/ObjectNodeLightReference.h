#pragma once

// LightManagerDefault and ISceneInstance supply their own versions of these
// helper templates. SafePointerList's declaration uses neither one.
#pragma push_macro("SafePointer")
#pragma push_macro("ECDynArray")
#undef SafePointer
#undef ECDynArray
#define SafePointer LightReferenceSafePointer
#define ECDynArray LightReferenceDynArray
#include "General/SafePointerList.h"
#pragma pop_macro("ECDynArray")
#pragma pop_macro("SafePointer")

namespace Renderer {
class ObjectNodeLightReference : public General::SafePointerList<Renderer::ObjectNodeLightReference> {
public:
    ObjectNodeLightReference(int p);
    virtual ~ObjectNodeLightReference();
    int unk18;
};
}
