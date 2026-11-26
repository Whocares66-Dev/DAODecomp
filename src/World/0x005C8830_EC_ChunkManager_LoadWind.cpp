// Candidate for 0x005C8830 EC::ChunkManager::LoadWind.

#define Vector3 WindVector3
#include "GraphicsStructures/CSpeedTreeWind.h"
#undef Vector3

#include "EC/ChunkManager.h"
#include "Graphics/ISceneInstance.h"

// FUNCTION: 0x005C8830
void EC::ChunkManager::LoadWind()
{
    if (!s2c.empty()) {
        scene->EnableSpeedTreeWorld(true);
        GraphicsStructures::SpeedTreeWorld* world = scene->speedTreeWorld;
        if (speedTreeWind != 0) {
            world->SetWind(0);
            delete speedTreeWind;
        }
        GraphicsStructures::CSpeedTreeWind* w =
            (GraphicsStructures::CSpeedTreeWind*)GraphicsStructures::CSpeedTreeWind::Create((void*)5);
        bool ok = w->LoadWnd(&s2c);
        if (ok) {
            speedTreeWind = w;
            world->SetWind(w);
            return;
        }
        scene->EnableSpeedTreeWorld(false);
        if (w != 0) {
            delete w;
        }
        return;
    }
    scene->EnableSpeedTreeWorld(false);
}