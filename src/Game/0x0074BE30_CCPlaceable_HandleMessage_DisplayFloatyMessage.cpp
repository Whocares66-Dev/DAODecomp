// Candidate for 0x0074BE30 CCPlaceable::HandleMessage_DisplayFloatyMessage.

namespace GUI {
class GUIFloatyLayer {
public:
    int AddMessageFloaty(void* object, void* text, int style, unsigned int colour, float duration);
};
}

class FloatyLayer {
public:
    static GUI::GUIFloatyLayer* Get();
};

class DisplayFloatyMessage {
public:
    int pad0[2];
    int pad1[8];
    unsigned int colour;  // +0x28
    float duration;       // +0x2c
};

class CCPlaceable {
public:
    int pad0;
    bool HandleMessage_DisplayFloatyMessage(DisplayFloatyMessage* msg);
};

// FUNCTION: 0x0074BE30
bool CCPlaceable::HandleMessage_DisplayFloatyMessage(DisplayFloatyMessage* msg)
{
    FloatyLayer::Get()->AddMessageFloaty(this, (char*)msg + 8, 4, msg->colour, msg->duration);
    return true;
}
