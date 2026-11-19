// Candidate for 0x00511050 EclipseGFxExternalInterface::Callback.

namespace GUI {
class ScaleformManager {
public:
    void DispatchExternalInterface(int a, int b, int c, int d);
};
}

extern GUI::ScaleformManager* g_scaleformManager;

class EclipseGFxExternalInterface {
public:
    void Callback(int a, int b, int c, int d);
};

// FUNCTION: 0x00511050
void EclipseGFxExternalInterface::Callback(int a, int b, int c, int d)
{
    if (a != 0 && g_scaleformManager != 0) {
        g_scaleformManager->DispatchExternalInterface(a, b, c, d);
    }
}
