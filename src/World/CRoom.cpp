#include "CRoom.h"
#include "EC/ModelPlacementArray.h"
#include "IAreaLayout.h"
#include "ECResMan/ResMan.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "RoomLoadingTask.h"
#include "ECBase/ECString.h"
#include "CClientExoApp.h"
#include "Math/SineFade.h"
#include "IRoomLayout.h"
#include "ECBase/ECDynArray.h"
#include "EC/ChunkManager.h"
#include "RoomMask.h"

bool CRoom::EnsurePoolId(int index)
{
    return true;
}

extern float DAT_00AE2E00;

extern float DAT_00AFFFAC;

extern float DAT_00B58750;

extern CClientExoApp* g_clientExoApp;

namespace EC {
class ChunkManager;
}


extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x005D2100
void CRoom::SetFadeEnabled(bool lit)
{
    fadeEnabled = lit;
    appliedDarkness = -1.0f;
}

// FUNCTION: 0x005D2150
void CRoom::StartDarknessFade(int seen, bool immediate)
{
    float fVar1 = darknessFade.current;
    float local_8 = 0.0f;
    switch (seen) {
    case 0: local_8 = 1.0f; break;
    case 2: local_8 = DAT_00B58750; break;
    }
    float dur = DAT_00AFFFAC;
    if (immediate ||
        (g_clientExoApp != 0 && g_clientExoApp->GetGameMode() == 9)) {
        dur = 0.0f;
    }
    darknessFade.from = fVar1;
    darknessFade.to = local_8;
    darknessFade.duration = dur;
    darknessFade.elapsed = 0.0f;
    if (dur > 0.0f) {
        darknessFade.current = fVar1;
        darknessFade.active = true;
    } else {
        darknessFade.current = local_8;
        darknessFade.active = false;
    }
    darknessLevel = darknessFade.current;
}

// FUNCTION: 0x005D22E0
bool CRoom::CanSeeRoom(int roomNumber)
{
    bool found = false;
    if (roomNumber == roomId) {
        found = true;
    } else {
        for (int i = 0; i < static_cast<int>(visibilityList.size()); ++i) {
            if (visibilityList[i] == static_cast<unsigned int>(roomNumber)) {
                found = true;
                break;
            }
        }
    }
    return found;
}

// FUNCTION: 0x005D2880
unsigned int CRoom::ResetPendingObjects()
{
    EC::ModelPlacementArray* mpa = reinterpret_cast<EC::ModelPlacementArray*>(GetModelPlacements());
    unsigned int n = mpa->count;
    pendingObjects.Clear(false);
    pendingObjects.ReserveIfAboveSize(n);
    for (unsigned int i = 0; i < n; ++i) {
        pendingObjects.push_back(0);
    }
    modelHandles = reinterpret_cast<int*>(pendingObjects.Begin());
    return n;
}

// FUNCTION: 0x005D2DF0
void CRoom::UpdateDarkness(float seconds)
{
    if (loadState == 1) {
        darknessFade.Advance(seconds);
        seconds = darknessFade.current;
        if (fadeEnabled == 0) {
            seconds = 0.0f;
        }
        if (seconds != appliedDarkness) {
            appliedDarkness = seconds;
            ApplyDarknessLevel(seconds);
        }
    }
}

// FUNCTION: 0x005D2F00
void CRoom::Load(int index, void* layout, bool background)
{
    if (loadState != 0) {
        ECBase::ECString::Format((ECBase::ECString*)&rimName, L"%ls_%i.rim", ((IAreaLayout*)layout)->layoutName.c_str(), roomId);
        ECResMan::ResMan* mgr = ECResMan::Manager();
        bool loaded = (mgr->GetRimLoadState(&rimName) == 2);
        if (background) {
            if (loaded) {
                QueueObjectTasks();
            } else {
                RoomLoadingTask* task = new RoomLoadingTask(this);
                if (poolIds[index] == -1 && !EnsurePoolId(index)) {
                    return;
                }
                loadState = 0;
                int b = poolIds[index + 2];
                int a = poolIds[index];
                if (!mgr->LoadRim((ECBase::ECString*)&rimName, true, (void*)task, 0, -1, a, b)) {
                    QueueObjectTasks();
                } else {
                    loadingInBackground = 1;
                }
            }
        } else {
            if (!loaded) {
                if (poolIds[index] == -1 && !EnsurePoolId(index)) {
                    return;
                }
                mgr->LoadRim((ECBase::ECString*)&rimName, false, 0, 0, -1, poolIds[index], poolIds[index + 2]);
            }
            loadState = 0;
            int count = (int)ResetPendingObjects();
            for (int i = 0; i < count; ++i) {
                void* placement = ((EC::ModelPlacementArray*)GetModelPlacements())->GetAt(i);
                GraphicsStructures::GraphicsStructuresManager* gsm = GraphicsStructures::GraphicsStructuresManager::Get();
                if (modelHandles[i] == 0) {
                    modelHandles[i] = (int)gsm->CreateObject((char*)placement + 0xb0);
                }
            }
            modelHandles = 0;
            TakeInObjects((EC::ChunkManager*)layout);
        }
    }
}

// FUNCTION: 0x005D31D0
void CRoom::SetState(int state, EC::ChunkManager* chunks, int unused)
{
    if (state != 1 && !loadingInBackground) {
        if (GetState() != state) {
            requestedState = state;
            switch (state) {
            case 3:
                if (loadState == 2) {
                    DiscardPendingObjects(chunks);
                    return;
                }
                if (loadState == 1) {
                    Unload(chunks, 0);
                }
                if (loadState == 0) {
                    DiscardPendingObjects(chunks);
                }
                loadState = 1;
                chunks->RemovePendingRoom(this);
                Unload(chunks, 0);
                return;
            case 4:
                if (loadState != 1 && loadState != 0) {
                    Load(1, chunks, true);
                    return;
                }
                chunks->RemovePendingRoom(this);
                return;
            case 5:
                if (loadState != 1) {
                    if (loadState == 0) {
                        chunks->AddPendingRoom(this);
                        return;
                    }
                    Load(1, chunks, false);
                    return;
                }
                break;
            }
        }
    }
}

// FUNCTION: 0x005D33D0
int CRoom::GetIndex()
{
    return index;
}

// FUNCTION: 0x005D33E0
float CRoom::GetDarknessLevel()
{
    return darknessLevel;
}

// FUNCTION: 0x00A285D0
bool CRoom::SeesRoom(CRoom* otherRoom)
{
    if (otherRoom != 0)
        return masks.IntersectsRoomMask(&otherRoom->masks);
    return false;
}
