// Candidate for 0x007215E0 GUI::GUIScreenshots::RegisterMessageHandlers.

#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {
class GUIScreenshots {
public:
    void RegisterHandler_SelectNoneAllScreenshotsMessage();
    void RegisterHandler_DeleteScreenshotsMessage();
    void RegisterHandler_UploadScreenshotsMessage();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x007215E0
void GUI::GUIScreenshots::RegisterMessageHandlers()
{
    GUIScreenshots* self = (GUIScreenshots*)MessageRegistry::Get();
    self->RegisterHandler_SelectNoneAllScreenshotsMessage();
    self = (GUIScreenshots*)MessageRegistry::Get();
    self->RegisterHandler_DeleteScreenshotsMessage();
    self = (GUIScreenshots*)MessageRegistry::Get();
    self->RegisterHandler_UploadScreenshotsMessage();
}
