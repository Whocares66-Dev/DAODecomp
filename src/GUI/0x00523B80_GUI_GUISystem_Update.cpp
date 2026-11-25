#include "GUI/GUISystem.h"
#include "GUI/ScaleformManager.h"
#include "MessageRegistry.h"

// FUNCTION: 0x00523B80
void GUI::GUISystem::Update(float a, float b, bool paused)
{
    if (guiVisible && scaleformManager != 0) {
        if (HasViewportChanged()) {
            scaleformManager->UpdateAllLayouts();
        }
        scaleformManager->Update(a, b, paused);
    }
    MessageRegistry* reg = MessageRegistry::Get();
    reg->DeliverPosted();
    if (guiVisible && scaleformManager != 0) {
        scaleformManager->DeliverAllTokens(paused);
    }
}
