// Candidate for 0x006F87A0 DebugOptions::GetSliderRange. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class SafePointerNameMap {
public:
    float* FindOrDefault(void* name);
};

class DebugOptions {
public:
    int pad0[0x270 / 4];
    SafePointerNameMap sliderRanges;
    float* GetSliderRange(void* name);
};

// FUNCTION: 0x006F87A0
float* DebugOptions::GetSliderRange(void* name)
{
    return sliderRanges.FindOrDefault(name);
}
