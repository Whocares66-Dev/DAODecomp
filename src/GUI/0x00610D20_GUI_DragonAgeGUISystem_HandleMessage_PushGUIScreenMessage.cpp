#include "GUI/DragonAgeGUISystem.h"
#include "PushGUIScreenMessage.h"

// FUNCTION: 0x00610D20
bool GUI::DragonAgeGUISystem::HandleMessage_PushGUIScreenMessage(const ::PushGUIScreenMessage& message)
{
    unsigned int sceneId = SceneIdByName(message.name);
    if (sceneId != 0xffffffff) {
        ShowAndPushScene(sceneId);
        return true;
    }
    return false;
}
