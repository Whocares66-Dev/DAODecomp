#pragma once
// GFxUserEventHandler: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"

class GFxUserEventHandler : public GFxState {
public:
  GFxUserEventHandler() : GFxState(State_UserEventHandler) {}

  virtual void HandleEvent(class GFxMovieView *pmovie,
                           const class GFxEvent &event) = 0;
};
