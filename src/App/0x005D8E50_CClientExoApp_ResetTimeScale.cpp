// Candidate for 0x005D8E50 CClientExoApp::ResetTimeScale

class TimeScaleHolds {
public:
    void FUN_005198D0(int v);
};

class CClientExoApp {
public:
    char pad0[0x2DC];
    TimeScaleHolds timeScaleHolds;
    void SetTimeScale(float scale, float duration, int unk);
    void ResetTimeScale();
};

// FUNCTION: 0x005D8E50
void CClientExoApp::ResetTimeScale()
{
    timeScaleHolds.FUN_005198D0(0);
    SetTimeScale(1.0f, 0.0f, -1);
}
