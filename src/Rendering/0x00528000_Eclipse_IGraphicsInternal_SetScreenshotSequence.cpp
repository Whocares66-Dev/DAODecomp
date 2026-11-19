namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void SetScreenshotSequence(const std::wstring& name);
private:
    char pad0[0x94];
    std::wstring screenshotSequence;
    int screenshotSequenceFrame;
};
}

// FUNCTION: 0x00528000
void Eclipse::IGraphicsInternal::SetScreenshotSequence(const std::wstring& name)
{
    screenshotSequence = name;
    screenshotSequenceFrame = 0;
}
