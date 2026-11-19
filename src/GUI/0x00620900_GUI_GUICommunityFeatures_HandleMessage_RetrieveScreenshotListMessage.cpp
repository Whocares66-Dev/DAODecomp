namespace GUI {
class GUIScreenshotSource {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void RetrieveScreenshotList();
};

class GUICommunityFeatures {
public:
    char pad0[0x1c];
    GUIScreenshotSource source1c;
    bool HandleMessage_RetrieveScreenshotListMessage(void* message);
};
}

// FUNCTION: 0x00620900
bool GUI::GUICommunityFeatures::HandleMessage_RetrieveScreenshotListMessage(void* message)
{
    source1c.RetrieveScreenshotList();
    return true;
}
