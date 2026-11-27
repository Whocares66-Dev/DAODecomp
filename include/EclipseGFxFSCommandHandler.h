#pragma once
#include "GFxFSCommandHandler.h"

class EclipseGFxFSCommandHandler : public GFxFSCommandHandler {
public:
  virtual void Callback(GFxMovieView *pmovie, const char *pcommand,
                        const char *parg);
};
