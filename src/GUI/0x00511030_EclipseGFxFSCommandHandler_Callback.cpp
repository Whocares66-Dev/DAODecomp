// Candidate for 0x00511030 EclipseGFxFSCommandHandler::Callback.

namespace GUI {
class ScaleformManager {
public:
    void DispatchFSCommand(int* a, int b, int c);
};
}

extern GUI::ScaleformManager* g_scaleformManager;

class EclipseGFxFSCommandHandler {
public:
    void Callback(int* a, int b, int c);
};

// FUNCTION: 0x00511030
void EclipseGFxFSCommandHandler::Callback(int* a, int b, int c)
{
    if (a != 0 && g_scaleformManager != 0) {
        g_scaleformManager->DispatchFSCommand(a, b, c);
    }
}
