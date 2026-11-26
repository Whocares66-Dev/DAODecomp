#include "GraphicsStructures/Object.h"
#include "Graphics/IRenderableNode.h"

bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

// FUNCTION: 0x005489A0
void GraphicsStructures::Object::OnFlagsChanged(unsigned int oldFlags)
{
    unsigned int curFlags = flags;
    if (MaskedFlagsDiffer(1, oldFlags, curFlags) || MaskedFlagsDiffer(2, oldFlags, curFlags)) {
        bool visible = (curFlags & 1) && !(curFlags & 2);
        Graphics::IRenderableNode** first;
        Graphics::IRenderableNode** last;
        ECBase::ECDynArray<Graphics::IRenderableNode*>* nodes = GetRenderableNodes();
        nodes->GetRange(&first, &last);
        for (; first < last; ++first) {
            Graphics::IRenderableNode* node = *first;
            unsigned int prev = node->flags;
            unsigned int next = prev;
            if (visible) {
                next &= ~0x200u;
            } else {
                next |= 0x200u;
            }
            node->flags = next;
            if (next != prev) {
                node->SyncUmbraProperties(prev);
            }
        }
        SyncUmbraProxyVisibility();
    } else if (MaskedFlagsDiffer(0x4000, oldFlags, curFlags)) {
        SyncUmbraProxyVisibility();
    }
}
