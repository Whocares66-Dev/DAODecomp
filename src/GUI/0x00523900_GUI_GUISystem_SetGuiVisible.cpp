// Candidate for 0x00523900 GUI::GUISystem::SetGuiVisible.

namespace GUI {

class ScaleformManager {
public:
    void SetRunning(bool on);
};

}
#include "GUI/GUISystem.h"
namespace GUI {


}

// FUNCTION: 0x00523900
void GUI::GUISystem::SetGuiVisible(bool visible)
{
    guiVisible = visible;
    ScaleformManager* m = scaleformManager;
    if (m != 0) {
        m->SetRunning(visible);
        return;
    }
}
