// Candidate for 0x0052A600 Eclipse::IGraphicsInternal::RenderFrame.

#include "Eclipse/UpdateAndRenderLoadingGUITask.h"

#include "Multithreading/ThreadManager.h"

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
void __cdecl BindMainRenderTarget(unsigned char flag);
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

namespace Graphics {
void __cdecl SelectRenderThreadDriver(bool threaded);
}

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x0052A600
void Eclipse::IGraphicsInternal::RenderFrame(bool present)
{
    if (loadingScreenOn)
    {
        if (loadingTask == 0)
        {
            WaitForRenderThread();
            loadingTask = new UpdateAndRenderLoadingGUITask();
            reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get())->QueueTask(loadingTask, 0);
        }
        return;
    }
    if (loadingTask != 0)
    {
        reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get())->RemoveTask(loadingTask);
        delete loadingTask;
        loadingTask = 0;
    }
    Graphics::SelectRenderThreadDriver(false);
    HandleDeviceEvents();
    if (renderer->slot13() != 0 && ((SlotObject*)renderer->slot13())->slot8())
    {
        WaitForRenderThread();
        ((ObjBCStandIn*)renderThreadDriver)->slot18();
        DisplayMovies();
        renderer->RenderMovieFrame();
        Graphics::SelectRenderThreadDriver(true);
        Renderer::BindMainRenderTarget(0);
        DrawGuiMovies();
        DrawOverlaySceneAndConsole();
        ((ObjBCStandIn*)renderThreadDriver)->slot19();
        SaveScreenshots();
        if (present)
            renderer->PresentSurface();
    }
    else
    {
        EndFrame(present);
    }
    Graphics::SelectRenderThreadDriver(false);
}
