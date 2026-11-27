#pragma once
// GFxFSCommandHandler: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"

class GFxFSCommandHandler : public GFxState {
public:
  GFxFSCommandHandler() : GFxState(State_FSCommandHandler) {}

  virtual void Callback(GFxMovieView *pmovie, const char *pcommand,
                        const char *parg) = 0;
};
