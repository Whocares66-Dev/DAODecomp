#include "ECBase/ECString.h"


#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00528000
void Eclipse::IGraphicsInternal::SetScreenshotSequence(const ECBase::ECString& name)
{
    screenshotSequence = name;
    screenshotSequenceFrame = 0;
}
