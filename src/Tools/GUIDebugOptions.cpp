#include "GUI/GUIDebugOptions.h"
#include "CommitOptionsMessage.h"
#include "CClientOptions.h"
#include "GUI/GUIScene.h"
#include "MessageRegistry.h"

extern CClientOptions* g_ClientOptions;

// FUNCTION: 0x0072A470
void GUI::GUIDebugOptions::Close()
{
    GUIScene::Close();
    CommitOptionsMessage msg;
    g_ClientOptions->HandleMessage_CommitOptionsMessage(msg);
}

// FUNCTION: 0x0072A9F0
void GUI::GUIDebugOptions::RegisterMessageHandlers()
{
    GUI::GUIDebugOptions* self = (GUI::GUIDebugOptions*)MessageRegistry::Get();
    self->RegisterHandler_TestMessage();
}
