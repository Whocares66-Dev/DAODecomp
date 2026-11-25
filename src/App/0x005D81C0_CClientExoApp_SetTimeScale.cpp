#include "ECBase/ECDynArray.h"

#include "Math/SineFade.h"
#include "CClientExoApp.h"



// FUNCTION: 0x005D81C0
void CClientExoApp::SetTimeScale(float target, float duration, unsigned int id)
{
    if (id != 0xffffffff && !timeScaleHolds.VectorContains(id)) {
        return;
    }
    timeScale.from = timeScale.current;
    timeScale.to = target;
    timeScale.duration = duration;
    timeScale.elapsed = 0.0f;
    if (duration > 0.0f) {
        double c = timeScale.current;
        *(volatile unsigned char*)&timeScale.active = 1;
        timeScale.current = (float)c;
        return;
    }
    timeScale.current = target;
    timeScale.active = 0;
}
