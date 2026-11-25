
// best attempt, score 89 (0 = match), GPT-6.1 Terra (Codex): Best score 89, 374 versus 398 bytes; first difference branch displacement at +0x116, loop body +0x123 to +0x13f lacks repeated checked-array bounds test, tail +0x154 and +0x16f uses different registers. Reading g_clientExoApp separately for worldTimer matched all instructions through +0x115; SceneCount condition corrected comparison direction. Tried loop comparison forms, pointer fields, signed index and bounds, declaration order, inline array access, and volatile member reads: optimizer folds repeated check or adds extra loads, best alternative score 94. Suspect original checked ECDynArray operator uses a source shape that inhibits optimizer elimination without volatile.
// Candidate for 0x0052A470 Eclipse::IGraphicsInternal::UpdateFrame.

#include "Eclipse/UpdateAndRenderLoadingGUITask.h"  // verified class header (tools/adopt.py)
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

#include "Eclipse/IGraphicsInternal.h"
namespace Renderer {
class Renderer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void RenderMovieFrame();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void PresentSurface();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void* slot13();
};
}

class SlotObject {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual bool slot8();
};

class ObjBCStandIn {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
};

class TimeSource {
public:
    virtual void slot0();
    virtual void slot1();
    virtual float slot2();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0xb8];
    TimeSource* timeSource;
};

class WorldTimer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual float GetDeltaSeconds();
};

class CClientExoApp {
public:
    char pad0[0xd4];
    WorldTimer* worldTimer;
    void UpdateGUI(float delta, float time);
};
extern CClientExoApp* g_clientExoApp;

namespace Graphics {
class MaterialPass {
public:
    static void __cdecl ResetParameterPool();
};
}

namespace GraphicsStructures {
void __cdecl ResetParticleVertexPools();
}

// FUNCTION: 0x0052A470
void Eclipse::IGraphicsInternal::UpdateFrame(bool stepWorld)
{
    if (g_clientExoApp != 0 && !loadingScreenOn)
    {
        if (loadingTask != 0)
            loadingTask->WaitUntilFinished();
        float dt;
        EclipseGame* game = EclipseGame::Get();
        float a = game->timeSource->slot2();
        if (a > (double)0.1f)
            dt = 0.1f;
        else
        {
            game = EclipseGame::Get();
            dt = game->timeSource->slot2();
        }
        CClientExoApp* app = g_clientExoApp;
        WorldTimer* wt = g_clientExoApp->worldTimer;
        app->UpdateGUI(dt, wt->GetDeltaSeconds());
    }
    if (renderer->slot13() != 0 && ((SlotObject*)renderer->slot13())->slot8())
    {
        if (stepWorld)
        {
            bool p = scene58->IsPhysicsSimulationEnabled();
            scene58->SetPhysicsSimulationEnabled(false);
            scene58->UpdatePhysics();
            scene58->SetPhysicsSimulationEnabled(p);
        }
        WaitForRenderThread();
        Graphics::MaterialPass::ResetParameterPool();
        return;
    }
    GraphicsStructures::ResetParticleVertexPools();
    int iVar5;
    bool bVar3 = f_115;
    bool bStack_4 = true;
    unsigned uVar8;
    for (uVar8 = 0; uVar8 < offscreenScenes.size(); uVar8 = uVar8 + 1)
    {
        Graphics::ISceneInstance* this_02 = offscreenScenes[uVar8];
        if (bVar3 != false)
            this_02->drawOnce = true;
        if (this_02->IsActive())
        {
            TickScene(this_02, false, false, bStack_4);
            bStack_4 = false;
        }
    }
    TickScene(scene58, true, stepWorld, bStack_4);
}





