#include "EclipseGFxFSCommandHandler.h"
#include "GUI/ScaleformManager.h"

extern GUI::ScaleformManager *g_scaleformManager;

// FUNCTION: 0x00511030
void EclipseGFxFSCommandHandler::Callback(GFxMovieView *pmovie,
                                          const char *pcommand,
                                          const char *parg) {
  if (pmovie != 0 && g_scaleformManager != 0) {
    g_scaleformManager->DispatchFSCommand(pmovie, (char *)pcommand, (int)parg);
  }
}

EclipseGFxFSCommandHandler *MakeEclipseGFxFSCommandHandler() {
  return new EclipseGFxFSCommandHandler;
}
