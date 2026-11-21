#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace GUI {
class ScaleformManager {
public:
    char pad0[0x204];
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ScaleformManager();
    void RegisterHandler_PlayMovieMessage();
    void RegisterHandler_StopMovieMessage();
    void RegisterHandler_GUICursorScrollUpMessage();
    void RegisterHandler_GUICursorScrollDownMessage();
    void RegisterHandler_GUICursorLeftButtonDownMessage();
    void RegisterHandler_GUICursorLeftButtonDblClickMessage();
    void RegisterHandler_GUICursorLeftButtonUpMessage();
    void RegisterHandler_GUICursorRightButtonDownMessage();
    void RegisterHandler_GUICursorRightButtonDblClickMessage();
    void RegisterHandler_GUICursorRightButtonUpMessage();
    void RegisterHandler_GUICursorMiddleButtonDownMessage();
    void RegisterHandler_GUICursorMiddleButtonDblClickMessage();
    void RegisterHandler_GUICursorMiddleButtonUpMessage();
};
}

// FUNCTION: 0x005166C0
void GUI::ScaleformManager::RegisterMessageHandlers()
{
    GUI::ScaleformManager* self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_PlayMovieMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_StopMovieMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorScrollUpMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorScrollDownMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorLeftButtonDownMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorLeftButtonDblClickMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorLeftButtonUpMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorRightButtonDownMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorRightButtonDblClickMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorRightButtonUpMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorMiddleButtonDownMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorMiddleButtonDblClickMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorMiddleButtonUpMessage();
}
