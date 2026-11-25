// Candidate for 0x005D8E50 CClientExoApp::ResetTimeScale

class TimeScaleHolds {
public:
    void FUN_005198D0(int v);
};

#include "CClientExoApp.h"


// FUNCTION: 0x005D8E50
void CClientExoApp::ResetTimeScale()
{
    timeScaleHolds.FUN_005198D0(0);
    SetTimeScale(1.0f, 0.0f, -1);
}
