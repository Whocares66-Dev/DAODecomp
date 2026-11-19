// Candidate for 0x00742160 SubAction::GetProgress.

class SubAction {
public:
    float GetProgress();
    char pad0[0xC];
    int elapsedMs;
    char pad1[0x4];
    int durationMs;
};

// FUNCTION: 0x00742160
float SubAction::GetProgress()
{
    float result = 1.0f;
    if (durationMs > 0) {
        result = (float)elapsedMs / (float)durationMs;
    }
    return result;
}
