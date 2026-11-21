#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {
class GUICommunityFeatures {
public:
    void RegisterHandler_RetrieveAchievementListMessage();
    void RegisterHandler_RetrieveAchievementInfoMessage();
    void RegisterHandler_ClearAchievementStatusMessage();
    void RegisterHandler_RetrieveScreenshotListMessage();
    void RegisterHandler_SelectScreenshotMessage();
    void RegisterHandler_UploadSelectedScreenshotsMessage();
    void RegisterHandler_DeleteSelectedScreenshotsMessage();
    void RegisterHandler_UnselectAllScreenshotsMessage();
    void RegisterHandler_ScreenshotInfoChangedMessage();
    void RegisterHandler_GUICanDeleteSSMessage();
    void RegisterHandler_FilterScreenshotListMessage();
    void RegisterHandler_LoadScreenshotInfoMessage();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x00627C70
void GUI::GUICommunityFeatures::RegisterMessageHandlers()
{
    GUICommunityFeatures* self = (GUICommunityFeatures*)MessageRegistry::Get();
    self->RegisterHandler_RetrieveAchievementListMessage();
    self = (GUICommunityFeatures*)MessageRegistry::Get();
    self->RegisterHandler_RetrieveAchievementInfoMessage();
    self = (GUICommunityFeatures*)MessageRegistry::Get();
    self->RegisterHandler_ClearAchievementStatusMessage();
    self = (GUICommunityFeatures*)MessageRegistry::Get();
    self->RegisterHandler_RetrieveScreenshotListMessage();
    self = (GUICommunityFeatures*)MessageRegistry::Get();
    self->RegisterHandler_SelectScreenshotMessage();
    self = (GUICommunityFeatures*)MessageRegistry::Get();
    self->RegisterHandler_UploadSelectedScreenshotsMessage();
    self = (GUICommunityFeatures*)MessageRegistry::Get();
    self->RegisterHandler_DeleteSelectedScreenshotsMessage();
    self = (GUICommunityFeatures*)MessageRegistry::Get();
    self->RegisterHandler_UnselectAllScreenshotsMessage();
    self = (GUICommunityFeatures*)MessageRegistry::Get();
    self->RegisterHandler_ScreenshotInfoChangedMessage();
    self = (GUICommunityFeatures*)MessageRegistry::Get();
    self->RegisterHandler_GUICanDeleteSSMessage();
    self = (GUICommunityFeatures*)MessageRegistry::Get();
    self->RegisterHandler_FilterScreenshotListMessage();
    self = (GUICommunityFeatures*)MessageRegistry::Get();
    self->RegisterHandler_LoadScreenshotInfoMessage();
}
