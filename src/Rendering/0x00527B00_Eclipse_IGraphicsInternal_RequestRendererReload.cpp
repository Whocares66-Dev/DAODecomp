// Candidate for 0x00527B00 Eclipse::IGraphicsInternal::RequestRendererReload. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Eclipse {
class IGraphicsInternal {
public:
    int pad0[59];          // +0x00 .. +0xEB
    bool rendererReloadRequested; // +0xEC
    void RequestRendererReload();
};
}

// FUNCTION: 0x00527B00
void Eclipse::IGraphicsInternal::RequestRendererReload()
{
    rendererReloadRequested = true;
}
