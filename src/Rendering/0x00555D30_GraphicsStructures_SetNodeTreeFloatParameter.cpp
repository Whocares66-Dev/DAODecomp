// Add the missing nonvirtual material operation without replacing the shared
// class definition or changing its layout. Object also has this flag member;
// the additional unused nonvirtual declaration there does not affect its layout.
#define unkED unkED; void SetFloatParameter(const ObjectNodeStorage::WideString&, float*, bool)
#include "GraphicsStructures/ObjectNode.h"
#undef unkED

namespace GraphicsStructures {
    void __cdecl SetNodeTreeFloatParameter(ObjectNode* node, const ObjectNodeStorage::WideString& name, float value);
}

// FUNCTION: 0x00555D30
void __cdecl GraphicsStructures::SetNodeTreeFloatParameter(ObjectNode* node, const ObjectNodeStorage::WideString& name, float value)
{
    ObjectNode* n = node;
    if (n->materialInstance != 0) {
        n->materialInstance->SetFloatParameter(name, &value, false);
    }
    for (unsigned i = 0; i < n->children.size(); ++i) {
        SetNodeTreeFloatParameter(n->children[i], name, value);
    }
}
