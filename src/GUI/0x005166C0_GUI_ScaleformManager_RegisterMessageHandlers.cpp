#include "GUI/ScaleformManager.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)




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
