#include "SharedCharacterStage.h"
#include "CClientExoApp.h"
#include "ModuleResourceManager.h"
#include <vector>
#include "ECBase/ECDynArray.h"

template <> void std::vector<unsigned int>::_Tidy() throw();

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

class CCWayPoint;

extern CClientExoApp *g_clientExoApp;

// FUNCTION: 0x007070F0
SharedCharacterStage::~SharedCharacterStage()
{
    reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(&objects)->Clear(false);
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
        CCWayPoint *wp = (CCWayPoint *)(g_clientExoApp->GetWayPointById(ids[i]));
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
