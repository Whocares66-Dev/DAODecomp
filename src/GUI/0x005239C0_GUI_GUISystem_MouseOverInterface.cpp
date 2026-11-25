// Candidate for 0x005239C0 GUI::GUISystem::MouseOverInterface. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {

class ScaleformManager {
public:
    void MouseOverInterface();
};

}
#include "GUI/GUISystem.h"
namespace GUI {


}

// FUNCTION: 0x005239C0
void GUI::GUISystem::MouseOverInterface()
{
    scaleformManager->MouseOverInterface();
}
