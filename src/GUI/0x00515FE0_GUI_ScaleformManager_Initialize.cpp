#include "Renderer/ScaleformRenderer.h"
#include "GFxLoader.h"
#include "EclipseGFxLog.h"
#include "EclipseGFxFileOpener.h"
#include "EclipseGFxFSCommandHandler.h"
#include "EclipseGFxExternalInterface.h"
#include "EclipseGFxUserEventHandler.h"
#include "EclipseGFxImageCreator.h"
#include "EclipseGFxImageLoader.h"
#include "GFxRenderConfig.h"
#include "GFxFontMap.h"
#include "gfx/GFxFontLib.h"
#include "gfx/GFxPlayer.h"
#include "Eclipse/IGraphics.h"
#include "GUI/ScaleformManager.h"

extern Eclipse::IGraphics* g_graphics;

// FUNCTION: 0x00515FE0
void GUI::ScaleformManager::Initialize(const ECBase::ECString& language) {
    RegisterClass();
    EclipseGFxLog* log = new EclipseGFxLog;
    GFxLoader& gfx = *reinterpret_cast<GFxLoader*>(loader);
    gfx.SetLog(log);
    GPtr<EclipseGFxFileOpener> file = *new EclipseGFxFileOpener;
    gfx.SetFileOpener(file);
    GPtr<EclipseGFxFSCommandHandler> command = *new EclipseGFxFSCommandHandler;
    gfx.SetFSCommandHandler(command);
    GPtr<EclipseGFxExternalInterface> external = *new EclipseGFxExternalInterface;
    gfx.SetExternalInterface(external);
    GPtr<EclipseGFxUserEventHandler> event = *new EclipseGFxUserEventHandler;
    gfx.SetUserEventHandler(event);
    GPtr<GFxRenderConfig> config = *new GFxRenderConfig;
    GRenderer* renderer = g_graphics->GetScaleformRenderer();
    if (renderer) config->SetRenderer(renderer);
    config->SetRenderFlags(GFxRenderConfig::RF_StrokeCorrect);
    gfx.SetRenderConfig(config);
    GPtr<GFxRenderStats> stats = *new GFxRenderStats;
    gfx.SetRenderStats(stats);
    GPtr<EclipseGFxImageCreator> creator = *new EclipseGFxImageCreator;
    gfx.SetImageCreator(creator);
    GPtr<EclipseGFxImageLoader> image = *new EclipseGFxImageLoader;
    gfx.SetImageLoader(image);
    GPtr<GFxFontMap> map = *new GFxFontMap;
    gfx.SetFontMap(map);
    map->MapFont("$TitleFont", "Nogard", GFxFontMap::MFF_Normal, 1.0f);
    map->MapFont("$BodyFont", "Dragon Text", GFxFontMap::MFF_Normal, 1.0f);
    GPtr<GFxFontLib> fonts = *new GFxFontLib;
    gfx.SetFontLib(fonts);
    ECBase::ECString fontPath = L"fonts_" + language + L".gfx";
    GPtr<GFxMovieDef> movie = *gfx.CreateMovie(fontPath.ToNarrow().c_str(), 0);
    if (!movie)
        movie = *gfx.CreateMovie("fonts_en-us.gfx", 0);
    fonts->AddFontsFrom(movie, true);
    LoadAtlasDescriptors();
}
