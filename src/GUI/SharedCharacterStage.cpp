#include "SharedCharacterStage.h"
#include "CClientExoApp.h"
#include "CResRef.h"
#include "Math/Vector4f.h"
#include "ModuleResourceManager.h"

extern CClientExoApp *g_clientExoApp;

// FUNCTION: 0x007070F0
SharedCharacterStage::~SharedCharacterStage()
{
    objects.Clear(false);
    DestroyContents();
    RIMTreeManager *mrm = g_clientExoApp->moduleResourceManager;
    if (mrm->rootTree != 0)
    {
        void *key = resRefAttribute.GetValueAddress();
        RIMTree *node = mrm->FindNode(key);
        if (node != 0)
        {
            RIMTree *tree = node->parent;
            mrm->Unload(tree);
            mrm->Update(0.0f);
        }
    }
}

// FUNCTION: 0x00707240
void SharedCharacterStage::GatherWaypoints()
{
    ECBase::ECDynArray<unsigned int> ids = objectIds;
    for (unsigned int i = 0; i < ids.size(); ++i)
    {
        CCWayPoint *wp = static_cast<CCWayPoint *>(g_clientExoApp->GetWayPointById(ids[i]));
        if (wp != 0)
        {
            objects.push_back(wp);
        }
    }
}

// FUNCTION: 0x0076AE60
ECBase::ECDynArray<CCWayPoint *> SharedCharacterStage::GetObjectList()
{
    return objects;
}

// FUNCTION: 0x007072E0
SharedCharacterStage::SharedCharacterStage(void *name)
    : CCArea(*static_cast<const ECBase::ECString *>(name) + L".are", 1, -1)
{
    sceneActive = 0;
    updateActive = 0;
    RIMTreeManager *mrm = g_clientExoApp->moduleResourceManager;
    if (mrm->rootTree != 0)
    {
        RIMTree *node = mrm->FindNode(name);
        if (node != 0)
        {
            if (!node->AreAllRimsLoaded())
            {
                mrm->RequestLoad(node->parent);
                mrm->Update(0.0);
            }
        }
    }
    Load();
    Math::Vector4f pos;
    pos.x = 0.0;
    pos.y = 0.0;
    pos.z = 0.0;
    LoadStaticPhysicsFile(&pos);
    GatherWaypoints();
}
