#include "CCObject.h"
#include "CDataArrays.h"

// Held out of src/Game/CCObject.cpp: the exe calls VfxManager::StartCameraShake 0x0079D4D0 as __thiscall
// (mov ecx,eax after VfxManager::Get), but include/VfxManager.h declares it static __stdcall.
class VfxManager {
public:
    static VfxManager* Get();
    void StartCameraShake(int durationMs, float a, float b, float c, float d);
};

// FUNCTION: 0x00695FE0
void CCObject::ApplyCameraShake(void* effect)
{
    CDataArrays* e = (CDataArrays*)effect;
    int durationMs = *(int*)((char*)effect + 0x2c);
    float a = e->GetFloat(0);
    float b = e->GetFloat(1);
    float c = e->GetFloat(2);
    float d = e->GetFloat(3);
    VfxManager::Get()->StartCameraShake(durationMs, a, b, c, d);
}
