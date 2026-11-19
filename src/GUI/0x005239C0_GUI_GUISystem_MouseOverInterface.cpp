// Candidate for 0x005239C0 GUI::GUISystem::MouseOverInterface. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {

class ScaleformManager {
public:
    void MouseOverInterface();
};

class GUISystem {
public:
    int pad0[0x120 / 4];
    ScaleformManager* scaleformManager;
    void MouseOverInterface();
};

}

// FUNCTION: 0x005239C0
void GUI::GUISystem::MouseOverInterface()
{
    scaleformManager->MouseOverInterface();
}
