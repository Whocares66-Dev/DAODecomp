// ObjectNode.h omits the vector setter defined at 0x004F3F40. Add its
// declaration alongside the material destructor without changing the layout.
#define MaterialObjectInstance() MaterialObjectInstance(); void SetParameter(void* name, void* value, int byRef)
#include "GraphicsStructures/ObjectNode.h"
#undef MaterialObjectInstance
namespace GraphicsStructures {
void __cdecl SetNodeTreeParameter(ObjectNode* node, void* name, void* value);
}
// FUNCTION: 0x00555ED0
void __cdecl GraphicsStructures::SetNodeTreeParameter(ObjectNode* node, void* name, void* value)
{
    ObjectNode* n = node;
    if (n->materialInstance != 0) n->materialInstance->SetParameter(name, value, 0);
    for (unsigned i = 0; i < n->children.size(); ++i) {
        SetNodeTreeParameter(n->children[i], name, value);
    }
}
