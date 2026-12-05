// The original translation unit of the object 0x00707000..0x007070F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SpellRimSlots.h"
#include "CScriptEvent.h"
#include "CCArea.h"
#include "SharedCharacterStage.h"
#include "CClientExoApp.h"
#include "EC/ChunkManager.h"
#include "IRoomLayout.h"
#include "Math/Vector4f.h"

extern CClientExoApp *g_clientExoApp;

// From src/Resources/0x00707000_SpellRimSlots_OnScriptEvent.cpp
// FUNCTION: 0x00707000
void __cdecl SpellRimSlots::OnScriptEvent(void *event)
{
    CScriptEvent *scriptEvent = static_cast<CScriptEvent *>(event);
    if (scriptEvent->type == 0x3f0)
    {
        unsigned int id = scriptEvent->GetInteger(0);
        ReleaseById(id);
    }
}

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
    void *object = (void *)RoomAt(&p);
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
