#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x005469C0
Graphics::MaterialObjectInstance* GraphicsStructures::Object::FindMaterialInstanceByNodeName(ObjectNode* node, const ECBase::ECString& nodeName)
{
    if (node != 0) {
        if (*reinterpret_cast<ECBase::ECString*>(node->GetName()) == nodeName) {
            return node->materialInstance;
        }
        if (node->children.size() != 0) {
            for (unsigned i = 0;; ++i) {
                if (!(i < node->children.size())) {
                    break;
                }
                Graphics::MaterialObjectInstance* r = this->FindMaterialInstanceByNodeName(node->children[i], nodeName);
                if (r != 0) {
                    return r;
                }
            }
        }
    }
    return 0;
}
