// Candidate for 0x007B49B0 GUI::GUIPaperdoll::HandleMessage_SetCameraPresetMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
struct CameraPresetMessage {
    int unk0;
    int preset;
};

// keeps its own GUIPaperdoll: C3861 'UpdateCamera': identifier not found
class GUIPaperdoll {
public:
    void UpdateCamera(int preset);
    bool HandleMessage_SetCameraPresetMessage(CameraPresetMessage* msg);
};
}

// FUNCTION: 0x007B49B0
bool GUI::GUIPaperdoll::HandleMessage_SetCameraPresetMessage(CameraPresetMessage* msg)
{
    UpdateCamera(msg->preset);
    return true;
}
