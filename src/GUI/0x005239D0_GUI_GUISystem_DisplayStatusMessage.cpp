// Candidate for 0x005239D0 GUI::GUISystem::DisplayStatusMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
    class GUIFloatyLayer {
    public:
        void DisplayStatusMessage(void* text, unsigned int colour);
    };

    class GUISystem {
    public:
        void DisplayStatusMessage(void* text, unsigned int colour);
    };
}

class FloatyLayer {
public:
    static GUI::GUIFloatyLayer* Get();
};

// FUNCTION: 0x005239D0
void GUI::GUISystem::DisplayStatusMessage(void* text, unsigned int colour)
{
    FloatyLayer::Get()->DisplayStatusMessage(text, colour);
}
