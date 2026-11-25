// Candidate for 0x0067A370 CCArea::HandleMessage_OnMinimapScaleChangedMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct MinimapScaleChangedMessage {
    int unk0;
    float scale;
};

class CCArea {
public:
    int pad0[0x574 / 4];
    float minimapScale;
    bool HandleMessage_OnMinimapScaleChangedMessage(const MinimapScaleChangedMessage* msg);
};

// FUNCTION: 0x0067A370
bool CCArea::HandleMessage_OnMinimapScaleChangedMessage(const MinimapScaleChangedMessage* msg)
{
    minimapScale = msg->scale;
    return true;
}
