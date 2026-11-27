#include "CProjectile.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "ProjectileCache.h"
#include "Graphics/IBaseObject.h"

namespace Math {
float __cdecl HomogeneousLength(const Vector4f& v);
}

extern ProjectileCache g_projectileCache;

// FUNCTION: 0x007E7390
bool CProjectile::LoadModel()
{
    if (projectileRow == 0) {
        return false;
    }
    ProjectileCache::ProjectileEntry* entry = static_cast<ProjectileCache::ProjectileEntry*>(g_projectileCache.GetEntry(projectileRow));
    ECBase::ECString modelName(*reinterpret_cast<const ECBase::ECString*>(&entry->modelName));
    vf70(modelName.c_str());
    AnimBase* anim = reinterpret_cast<AnimBase*>(GetAnimation());
    if (anim->modelLods->currentModel != 0) {
        anim->Unload();
    }
    if (!anim->LoadModel(&modelName, (unsigned int)-1, -1, 0, &position, &placementRotation, 0)) {
        MarkForRemoval();
        return false;
    }
    anim->AddTree(modelName + ".anb", 5);
    Graphics::IBaseObject* model = anim->modelLods->currentModel;
    if (model != 0) {
        Math::Vector4f c0(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c1(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c2(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c3(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c4(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c5(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c6(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c7(0.0f, 0.0f, 0.0f, 1.0f);
        model->GetWorldBoundingBoxCorners(&c0, &c1, &c2, &c3, &c4, &c5, &c6, &c7);
        modelLength = Math::HomogeneousLength(Math::Vector4f::SubHomogeneous(c1, c0));
        modelWidth = Math::HomogeneousLength(Math::Vector4f::SubHomogeneous(c1, c2));
    }
    return true;
}
