#include "ECBase/ECString.h"


namespace Eclipse {
class IGraphicsInternal {
public:
    void SetScreenshotSequence(const ECBase::ECString& name);
private:
    char pad0[0x94];
    ECBase::ECString screenshotSequence;
    int screenshotSequenceFrame;
};
}

// FUNCTION: 0x00528000
void Eclipse::IGraphicsInternal::SetScreenshotSequence(const ECBase::ECString& name)
{
    screenshotSequence = name;
    screenshotSequenceFrame = 0;
}
