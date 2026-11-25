#include "AnimModelLods.h"
#include "AnimBase.h"
#include "ECBase/ECString.h"
#include "Graphics/IAnimatable.h"

// The tree name is the caller's temporary, built before the node is reached (no /GS buffer cookie).
static __forceinline int NodeLength(const ECBase::ECString& tree, AnimBase* self, void* name)
{
    Graphics::IAnimatable* node = self->modelLods->currentModel->AsAnimatable();
    int r = (int)(node->GetClipLength((ECBase::ECString*)name, &tree) * 1000.0);
    return r;
}

// FUNCTION: 0x00A5EE50
int AnimBase::GetNodeLengthByName(void* param_1)
{
    void* tree = FindTreeNameForClip((const ECBase::ECString*)param_1);
    if (tree != 0) {
        Graphics::IAnimatable* node = modelLods->currentModel->AsAnimatable();
        return (int)(node->GetClipLength((ECBase::ECString*)param_1, tree) * 1000.0);
    }
    return NodeLength(L"", this, param_1);
}
