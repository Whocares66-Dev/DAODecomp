#include "Graphics/GraphicsDriver.h"
#include "IGUISystem.h"
#include "Eclipse/UpdateAndRenderLoadingGUITask.h"
#include "GRenderer.h" // verified class header (tools/adopt.py)
#ifdef Yield
#undef Yield
#endif

namespace Multithreading
{
void Yield();
}

namespace Multithreading
{
void __cdecl Sleep(unsigned int ms);
}

namespace Graphics
{
void *__cdecl GetCurrentDriver();
}

#include "Eclipse/IGraphicsInternal.h"
#undef Yield

#include "CClientExoApp.h"

extern Eclipse::IGraphicsInternal *g_graphics;

// From
// src/GUI/0x005272D0_Eclipse_UpdateAndRenderLoadingGUITask_WaitUntilFinished.cpp
// FUNCTION: 0x005272D0
void Eclipse::UpdateAndRenderLoadingGUITask::WaitUntilFinished()
{
    while (!unk18)
    {
        Multithreading::Yield();
    }
}

// From src/GUI/0x00528940_Eclipse_UpdateAndRenderLoadingGUITask_Execute.cpp
// FUNCTION: 0x00528940
int Eclipse::UpdateAndRenderLoadingGUITask::Execute(float unused)
{
    Multithreading::Sleep(0x42);
    if (g_graphics->GetByte_0x16C())
    {
        if (g_clientExoApp != 0)
        {
            IGUISystem *gs = g_clientExoApp->guiSystem;
            if (gs != 0)
                gs->Update(0.06599999964237213f, 0.06599999964237213f, 1);
        }
        Eclipse::IGraphicsInternal *gfx = g_graphics;
        Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        Graphics::GraphicsDriver *s = drv->GetWrappedDriver();
        s->Clear(1);
        s->BeginScene();
        if (gfx->GetScaleformRenderer() != 0)
        {
            ((GRenderer *)gfx->GetScaleformRenderer())->BeginFrame();
        }
        gfx->DrawGuiMovies();
        s->EndScene();
        if (s->Present())
        {
            if (g_graphics->GetByte_0x16C())
            {
                return 2;
            }
        }
    }
    this->unk18 = true;
    return 3;
}

Eclipse::UpdateAndRenderLoadingGUITask *CreateUpdateAndRenderLoadingGUITaskForVerification()
{
    return new Eclipse::UpdateAndRenderLoadingGUITask;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int Eclipse::UpdateAndRenderLoadingGUITask::GetStageCount()
{
    return 1;
}
