// Candidate for 0x00527B10 Eclipse::IGraphicsInternal::EnableGameRendering. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Eclipse/IGraphics.h"  // verified class header (tools/adopt.py)
extern unsigned char g_gameRenderingEnabled;

class TexManager {
public:
    static void EnableAsyncLoading();
    static void EnableTexturePool();
};

namespace Eclipse {


class IGraphicsInternal : public Eclipse::IGraphics {
public:
    int pad0[0x110 / 4];  // vptr of IGraphics occupies +0..+4
    unsigned char gameRenderingFlag;
    virtual void EnableGameRendering();
    virtual ~IGraphicsInternal();
};
}

// FUNCTION: 0x00527B10
void Eclipse::IGraphicsInternal::EnableGameRendering()
{
    gameRenderingFlag = 1;
    g_gameRenderingEnabled = 1;
    TexManager::EnableAsyncLoading();
    TexManager::EnableTexturePool();
}
