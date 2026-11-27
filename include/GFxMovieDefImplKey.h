#pragma once
#include "GRefCountBase.h"
#include "GFxResource.h"

#include "GFxResourceData/DataInterface.h"

class GFxMovieDefImplKey : public GRefCountBase<GFxMovieDefImplKey> {
public:
  virtual ~GFxMovieDefImplKey(); // slot 0, 0x009186C0
  __forceinline GFxMovieDefImplKey(GFxResource *a, GFxResource *b) throw();
  static GFxResourceData *FUN_00917EC0(GFxResourceData *out, GFxResource *a,
                                       GFxResource *b);
  GFxResource *unk10;
  GFxResource *unk14;
};
