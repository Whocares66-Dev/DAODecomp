#include "Graphics/MaterialObjectManager.h"  // verified class header (tools/adopt.py)
// The independently verified node header also declares these helper types.
#define wstring ObjectNodeWString
#define IMemoryFootprint ObjectNodeMemoryFootprint
// Supplement the header's incomplete material API without changing any fields.
// Both occurrences of unkED remain intact; the added methods are nonvirtual.
#define unkED unkED; void SetMaterialObject(void* objectHandle)
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#undef unkED
#undef IMemoryFootprint
#undef wstring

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
        Multithreading::SynchSafePointer<int> local = mgr->GetObject(materialName);
        n->materialInstance->SetMaterialObject(&local);
    }
    unsigned int i = 0;
    for (; i < (unsigned int)n->children.size(); ++i) {
        ObjectNode*& child = (i < (unsigned int)n->children.size())
            ? n->children.first[i]
            : ECBase::ECDynArray<ObjectNode*>::s_default;
        SetNodeTreeMaterial(child, materialName);
    }
}
