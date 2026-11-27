#include "GFxSharedState.h"

// FUNCTION: 0x0090C2C0
void GFxSharedState::SetState(GFxState::StateType type, GFxState *state) {
  GFxSharedState *shared = GetSharedImpl();
  if (shared)
    shared->SetState(type, state);
}

// FUNCTION: 0x0090C2E0
GFxState *GFxSharedState::GetStateAddRef(GFxState::StateType type) const {
  GFxSharedState *shared = GetSharedImpl();
  if (shared)
    return shared->GetStateAddRef(type);
  return 0;
}

// FUNCTION: 0x0090C300
void GFxSharedState::GetStatesAddRef(GFxState **list,
                                     const GFxState::StateType *types,
                                     UInt count) const {
  GFxSharedState *shared = GetSharedImpl();
  if (shared)
    shared->GetStatesAddRef(list, types, count);
}
