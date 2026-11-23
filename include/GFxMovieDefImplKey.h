#pragma once
#include "GRefCountBase.h"

#include "GFxResourceData/DataInterface.h"

class GFxMovieDefImplKey : public GRefCountBase<GFxMovieDefImplKey> {
public:
    virtual ~GFxMovieDefImplKey();  // slot 0, 0x009186C0
    __forceinline GFxMovieDefImplKey(GRefCountBaseImpl* a, GRefCountBaseImpl* b) throw();
    static GFxResourceData* FUN_00917EC0(GFxResourceData* out, GRefCountBaseImpl* a, GRefCountBaseImpl* b);
    GRefCountBaseImpl* unk10;
    GRefCountBaseImpl* unk14;
};



