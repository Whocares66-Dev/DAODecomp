#include "Graphics/IBaseObject.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "AnimBase.h"
#include "AnimBaseWield.h"

namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }

// The parameter name is the caller's temporary, built before the material is reached (no /GS buffer cookie).
static __forceinline void SetHeraldryTexture(const ECBase::ECString& name, ECBase::ECDynArray<unsigned int>& list,
                                             unsigned int i, const ECBase::ECString* heraldryMap)
{
    Graphics::IRenderableNode** pp;
    if (!list.RawFirst() || i >= list.InlineSize()) pp = &PtrVector_AtOrDefault::s_default;
    else pp = (Graphics::IRenderableNode**)list.RawFirst() + i;
    Graphics::IRenderableNode* obj = *pp;
    static_cast<Graphics::MaterialObjectInstance*>(obj->GetMaterialInstance())->SetTextureParameter(name, *heraldryMap);
}

// FUNCTION: 0x00A675D0
bool AnimBaseWield::SetWeaponHeraldryMap(unsigned char slot, void* heraldryMap)
{
    const ECBase::ECString* map = (const ECBase::ECString*)heraldryMap;
    if ((unsigned char)(slot - 3) <= 1 && !map->empty()) {
        if (GetWeapon(slot) != 0) {
            ECBase::ECDynArray<unsigned int> list(0);
            Graphics::IBaseObject* w = GetWeapon(slot);
            w->GetNodesOfKind(1, &list);
            for (unsigned int i = 0; i < list.InlineSize(); i++) {
                SetHeraldryTexture(L"mml_tHeraldryMap", list, i, map);
            }
        }
    }
    return true;
}
