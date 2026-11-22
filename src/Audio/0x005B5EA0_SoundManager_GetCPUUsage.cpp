#include "EclipsePrivate/CContentRenderer.h"

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    bool GetCPUUsage(float* dsp, float* stream, float* update, float* total);
};

// FUNCTION: 0x005B5EA0
bool SoundManager::GetCPUUsage(float* dsp, float* stream, float* update, float* total)
{
    if (renderer != 0) {
        return renderer->GetCPUUsage(dsp, stream, update, total);
    }
    return false;
}
