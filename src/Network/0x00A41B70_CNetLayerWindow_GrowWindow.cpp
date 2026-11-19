// Candidate for 0x00A41B70 CNetLayerWindow::GrowWindow.

class CNetLayerWindow {
public:
    char pad0[0x92c];
    unsigned int windowSize;
    void GrowWindow();
};

// FUNCTION: 0x00A41B70
void CNetLayerWindow::GrowWindow()
{
    if (windowSize < 0x10)
        windowSize = windowSize * 2;
}
