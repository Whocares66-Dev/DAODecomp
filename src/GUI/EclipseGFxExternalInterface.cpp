#include "EclipseGFxExternalInterface.h"
#include "GUI/ScaleformManager.h"

extern GUI::ScaleformManager *g_scaleformManager;

// FUNCTION: 0x00511050
void EclipseGFxExternalInterface::Callback(GFxMovieView *movieView,
                                           const char *methodName,
                                           const GFxValue *args,
                                           UInt argCount) {
  if (movieView != 0 && g_scaleformManager != 0) {
    g_scaleformManager->DispatchExternalInterface(movieView, (char *)methodName,
                                                  (int)args, (int)argCount);
  }
}

EclipseGFxExternalInterface *CreateEclipseGFxExternalInterface() {
  return new EclipseGFxExternalInterface;
}
