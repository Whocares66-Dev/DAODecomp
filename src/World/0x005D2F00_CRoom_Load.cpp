#include "CRoom.h"
#include "IAreaLayout.h"
#include "ECResMan/ResMan.h"
#include "EC/ModelPlacementArray.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "RoomLoadingTask.h"
#include "ECBase/ECString.h"

bool CRoom::EnsurePoolId(int index)
{
    return true;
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
                if (!mgr->LoadRim((ECBase::ECString*)&rimName, true, (int)task, 0, -1, a, b)) {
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
