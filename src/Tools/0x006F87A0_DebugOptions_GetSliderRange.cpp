// Candidate for 0x006F87A0 DebugOptions::GetSliderRange. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

#include "SafePointerNameMap.h" // verified class header (tools/adopt.py)
class DebugOptions
{
  public:
    int pad0[0x270 / 4];
    SafePointerNameMap sliderRanges;
    float *GetSliderRange(void *name);
};

// FUNCTION: 0x006F87A0
float *DebugOptions::GetSliderRange(void *name)
{
    return static_cast<float *>(sliderRanges.FindOrDefault(name));
}
