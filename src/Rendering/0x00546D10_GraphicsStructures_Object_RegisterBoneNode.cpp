#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Eclipse/IGraphicsInternal.h"

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00546D10
void GraphicsStructures::Object::RegisterBoneNode(int index, ObjectNode* node)
{
    ECBase::ECString* name = reinterpret_cast<ECBase::ECString*>(node->GetName());
    if (headBaseNodeIndex == -1) {
        bool eq = name->operator==(*(const ECBase::ECString*)GetHeadBaseNodeName());
        if (eq) {
            headBaseNodeIndex = index;
            goto done;
        }
    }
    if (trackedNode == 0 && g_graphics != 0) {
        if (g_graphics->IsGameRenderingEnabled()) {
            if (name->EqualsNoCase(&s_rootBoneName)) {
                trackedNode = node;
            }
        }
    }
done:
    if (index != -1 && (unsigned)index < boneNodes.size())
        boneNodes[index] = node;
}