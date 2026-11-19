// Candidate for 0x00624850 GUI::GUICommunityFeatures::HandleMessage_FilterScreenshotListMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUICommunityFeatures {
public:
    void ApplyFilter(int value);
    bool HandleMessage_FilterScreenshotListMessage(void* message);
};
}

// FUNCTION: 0x00624850
bool GUI::GUICommunityFeatures::HandleMessage_FilterScreenshotListMessage(void* message)
{
    ApplyFilter(*(int*)((char*)message + 4));
    return true;
}
