#include "PCH/GamePCH.h"
#include "SharedCharacterStage.h"
#include "CClientExoApp.h"
#include "ModuleResourceManager.h"
#include "EC/ChunkManager.h"
#include "IRoomLayout.h"
#include "Math/Vector4f.h"
namespace ECBase { class ECString; }

extern CClientExoApp *g_clientExoApp;

// NOTE: 0x00707020 and 0x00707040 are actually SharedCharacterStage methods
// (accessing SharedCharacterStage::previousActiveArea at +0x6E8, past
// sizeof(CCArea) == 0x6E8); kept on CCArea to match DAOAddressLibrary.
// FUNCTION: 0x00707020
void CCArea::RestorePreviousActive()
{
    sceneActive = 0;
    CCArea *prev = static_cast<SharedCharacterStage *>(this)->previousActiveArea;
    if (prev != 0)
    {
        prev->SetSceneActive(true);
    }
}

// FUNCTION: 0x00707040
void CCArea::ActivateSavingPrevious()
{
    static_cast<SharedCharacterStage *>(this)->previousActiveArea = g_clientExoApp->GetControlledCreatureArea();
    SetSceneActive(true);
    Math::Vector4f p;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    sceneActive = 1;
    IRoomLayout *object = (void *)RoomAt(&p);
    SetFocusObject(object);
    EC::ChunkManager *cm = chunkManager_658;
    if (cm != 0)
    {
        int index = 0;
        unsigned int count = cm->GetRoomCount();
        if ((int)count > 0)
        {
            do
            {
                IRoomLayout *room = cm->GetRoomAtIndex(index);
                if (room != 0)
                {
                    room->SetSeen(1, 0);
                }
                index = index + 1;
                count = cm->GetRoomCount();
            } while (index < (int)count);
        }
    }
}

// FUNCTION: 0x007070F0
SharedCharacterStage::~SharedCharacterStage()
{
    objects.Clear(false);
    DestroyContents();
    RIMTreeManager *mrm = g_clientExoApp->moduleResourceManager;
    if (mrm->rootTree != 0)
    {
        ECBase::ECString *key = resRefAttribute.GetValueAddress();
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
        CCWayPoint *wp = g_clientExoApp->GetWayPointById(ids[i]);
        if (wp != 0)
        {
            objects.push_back(wp);
        }
    }
}

// FUNCTION: 0x007072E0
SharedCharacterStage::SharedCharacterStage(ECBase::ECString *name)
    : CCArea(*name + L".are", 1, -1)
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

// FUNCTION: 0x00AD1B10 `dynamic initializer for 's_defaultCharStageName''
// FUNCTION: 0x00AD7450 `dynamic atexit destructor for 's_defaultCharStageName''
ECBase::ECString s_defaultCharStageName(L"char_stage");

// FUNCTION: 0x00AD1B30 `dynamic initializer for 'g_partyPickerName''
// FUNCTION: 0x00AD7460 `dynamic atexit destructor for 'g_partyPickerName''
ECBase::ECString g_partyPickerName(L"partypicker");
