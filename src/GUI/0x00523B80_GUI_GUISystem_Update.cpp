#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
namespace GUI {

class ScaleformManager {
public:
    void UpdateAllLayouts();
    void Update(float a, float b, int c);
    void DeliverAllTokens(int paused);
};

}
#include "GUI/GUISystem.h"
namespace GUI {


}



// FUNCTION: 0x00523B80
void GUI::GUISystem::Update(float a, float b, int c)
{
    if (guiVisible && scaleformManager != 0) {
        if (HasViewportChanged()) {
            scaleformManager->UpdateAllLayouts();
        }
        scaleformManager->Update(a, b, c);
    }
    MessageRegistry* reg = MessageRegistry::Get();
    reg->DeliverPosted();
    if (guiVisible && scaleformManager != 0) {
        scaleformManager->DeliverAllTokens(c);
    }
}
