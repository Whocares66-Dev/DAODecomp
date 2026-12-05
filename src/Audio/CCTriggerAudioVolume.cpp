// The original translation unit of the object 0x0079B550..0x0079B6B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AudioPCH.h"
#include "CCTriggerAudioVolume.h"
#include "CClientExoApp.h"

int CCTriggerAudioVolume::s_dataClass;

// FUNCTION: 0x0079B550
CCTriggerAudioVolume::CCTriggerAudioVolume() : boundingRadius(0.0f), sounds(0)
{
    unk534 = 4.0f;
}

// FUNCTION: 0x0079B5F0
int CCTriggerAudioVolume::GetDataClass()
{
    return s_dataClass;
}
