#include "../../include/SubActionProgress.h"

class ClampedUnitFloat {
public:
    void SetValue(float value);
};

// From src/Game/0x006A9640_SubActionProgress_SubActionProgress.cpp
// FUNCTION: 0x006A9640
SubActionProgress::SubActionProgress()
    : progress(0.0f)
{
    interrupted = 0;
    subActionType = 0;
    ((ClampedUnitFloat*)this)->SetValue(0.0f);
    interrupted = 0;
}
