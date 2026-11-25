#include "Graphics/IBaseObject.h"
#include "Graphics/IRenderableNode.h"
#include "ECBase/ECDynArray.h"
#include "AnimBase.h"
#include "AnimBaseWield.h"

namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }

// FUNCTION: 0x00A67510
bool AnimBaseWield::ApplyWeaponTint(void* tint, unsigned char slot)
{
    if ((unsigned char)(slot - 3) <= 1) {
        Graphics::IBaseObject* weapon = GetWeapon((int)slot);
        if (weapon != 0) {
            ECBase::ECDynArray<unsigned int> list(0);
            weapon->GetNodesOfKind(1, &list);
            for (unsigned int i = 0; i < list.InlineSize(); ++i) {
                Graphics::IRenderableNode** p = i < list.InlineSize()
                    ? (Graphics::IRenderableNode**)&list.CheckedAt(i) : &PtrVector_AtOrDefault::s_default;
                SetTintMaskColors(*p, tint);
            }
        }
    }
    return true;
}
