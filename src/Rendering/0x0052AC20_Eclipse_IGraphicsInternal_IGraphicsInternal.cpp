#include "Eclipse/IGraphicsInternal.h"

// FUNCTION: 0x0052AC20
Eclipse::IGraphicsInternal::IGraphicsInternal()
    : objects(0), pillarboxOn(false), mutex18(true, 0), offscreenScenes(0), str74(L"RenderComponent"),
      event90(0, 0), screenshotSequence(), f_c9(0), applicationTimePaused(0), f_cb(true), strD0(),
      fieldF0(0), guiMovies(GuiMovieEntry()), objD(0), objE(0), vignetteMaterial(0), vignetteMesh(0),
      gameRenderingFlag(0), f_115(false), unk118(0), vecRange(0), screenshotName(), hideInterface(0),
      field158(0), vec15C(0), loadingScreenOn(false), loadingTask(0), deferredDeletes(0)
{
    field50 = 0x400;
    field54 = 0x300;
    frameSeconds = 0.0f;
    overlay60 = 0;
    scene58 = 0;
    field48 = 0.0;
    renderer = 0;
    applicationTime = 0.0;
    directDriver = 0;
    threadedDriver = 0;
    renderThreadDriver = 0;
    submitDriver = 0;
    unk38 = 0;
    f_c4 = false;
    f_c5 = false;
    f_c6 = true;
    f_c7 = false;
    f_c8 = 0;
    rendererReloadRequested = false;
    fieldED = false;
    screenshotSequenceFrame = 0;
}




