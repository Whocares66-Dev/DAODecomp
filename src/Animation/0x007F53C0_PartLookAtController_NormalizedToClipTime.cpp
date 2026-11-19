// Candidate for 0x007F53C0 PartLookAtController::NormalizedToClipTime. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

extern double g_secondsPerAnimationFrame;

class PartLookAtController {
public:
    int pad0[8];
    float sweepLength;
    float NormalizedToClipTime(float u);
};

// FUNCTION: 0x007F53C0
float PartLookAtController::NormalizedToClipTime(float u)
{
    return sweepLength * u + g_secondsPerAnimationFrame;
}
