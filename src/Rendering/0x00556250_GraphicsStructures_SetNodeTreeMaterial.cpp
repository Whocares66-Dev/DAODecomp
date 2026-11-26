#include "Graphics/MaterialObjectManager.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {
void __cdecl SetNodeTreeMaterial(void* node, void* materialName);
}

// FUNCTION: 0x00556250
void __cdecl GraphicsStructures::SetNodeTreeMaterial(void* node, void* materialName)
{
    ObjectNode* n = (ObjectNode*)node;
    Graphics::MaterialObjectInstance* mat = n->materialInstance;
    if (mat != 0) {
        Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
        Graphics::MaterialObjectManager::Handle local = mgr->GetObject(materialName);
        n->materialInstance->SetMaterialObject(&local);
    }
    unsigned int i = 0;
    for (; i < (unsigned int)n->children.size(); ++i) {
        ObjectNode*& child = n->children[i];
        SetNodeTreeMaterial(child, materialName);
    }
}
