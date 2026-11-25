#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/IBaseObject.h"
#include "AnimModelLods.h"
#include "AnimBase.h"
#include "AnimBaseWield.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

// the vector's resize(n) is out of line (0x005AE960)
template<> void std::vector<unsigned int>::resize(size_type);

namespace PtrVector_AtOrDefault {
extern Graphics::IRenderableNode* s_default;
}

// FUNCTION: 0x00A672F0
bool AnimBaseWield::LoadWeapon(void* name, int slot, void* a, void* b, void* c)
{
    bool loaded;
    unsigned char idx = (unsigned char)(slot - 3);
    if (idx <= 1) {
        unsigned int i;
        {
            loaded = weaponLods[idx]->LoadModel(name, L"weapon", (int)a, (int)b, (int)c, 0);
        }
        weaponAttachIndex[idx] = -1;
        if (loaded) {
            AddModelToScene(weaponLods[idx]->currentModel);
            static ECBase::ECDynArray<unsigned int> s_meshList(0);
            s_meshList.resize(0);
            AnimModelLods* lod = weaponLods[idx];
            Graphics::IBaseObject* weapon = lod->currentModel;
            weapon->GetNodesOfKind(1, &s_meshList);

            int count = s_meshList.InlineSize();
            for (i = 0; (int)i < count; ++i) {
                Graphics::IRenderableNode** p;
                if (s_meshList.RawFirst() != 0) {
                    if (i < s_meshList.InlineSize()) p = (Graphics::IRenderableNode**)s_meshList.RawFirst() + i;
                    else p = &PtrVector_AtOrDefault::s_default;
                } else p = &PtrVector_AtOrDefault::s_default;
                Graphics::IRenderableNode* obj = *p;
                Graphics::MaterialObjectInstance* mo = static_cast<Graphics::MaterialObjectInstance*>(obj->GetMaterialInstance());
                if (mo != 0) {
                    mo->SetTextureParameter(L"mml_tGoreMap", "Gore_Default");
                }
            }
            weaponLods[idx]->currentModel->SetTintColor((char*)this + 0x1c);
        }
    } else { loaded = false; }
    return loaded;
}
