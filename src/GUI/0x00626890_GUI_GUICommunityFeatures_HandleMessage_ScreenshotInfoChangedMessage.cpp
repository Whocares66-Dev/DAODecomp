// Candidate for 0x00626890 GUI::GUICommunityFeatures::HandleMessage_ScreenshotInfoChangedMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUICommunityFeatures {
public:
    void ReadScreenshotInfoAt(int index);
    bool HandleMessage_ScreenshotInfoChangedMessage(void* message);
};
}

// FUNCTION: 0x00626890
bool GUI::GUICommunityFeatures::HandleMessage_ScreenshotInfoChangedMessage(void* message)
{
    ReadScreenshotInfoAt(*(int*)((char*)message + 4));
    return true;
}
