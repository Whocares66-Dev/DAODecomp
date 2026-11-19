// Candidate for 0x00517390 EclipseGFxImageLoader::LoadImage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformManager {
public:
    void LoadImage(int arg);
};
}

extern GUI::ScaleformManager* g_scaleformManager;

class EclipseGFxImageLoader {
public:
    void LoadImage(int arg);
};

// FUNCTION: 0x00517390
void EclipseGFxImageLoader::LoadImage(int arg)
{
    g_scaleformManager->LoadImage(arg);
}
