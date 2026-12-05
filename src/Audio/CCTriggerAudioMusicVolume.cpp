#include "CResGFF.h"
#include "CCTriggerAudioMusicVolume.h"
#include "SoundManager.h"
#include "CClientExoApp.h"
#include "Gff4/RootedFile.h"

// FUNCTION: 0x0079A480
int CCTriggerAudioMusicVolume::Load(void *gff, void *gffStruct, int mode)
{
    return CCTrigger::Load(gff, gffStruct, mode);
}

// FUNCTION: 0x0079B440
CCTriggerAudioMusicVolume::CCTriggerAudioMusicVolume()
{
    enterStateDelaySeconds = 0.0f;
    enterState = 0;
    exitStateDelaySeconds = 0.0f;
    exitState = 0;
    controlledCreatureInside = 0;
}

// From src/Audio/0x0079B4A0_CCTriggerAudioMusicVolume_GetDataClass.cpp
// FUNCTION: 0x0079B4A0
int CCTriggerAudioMusicVolume::GetDataClass()
{
    return s_dataClass;
}

int CCTriggerAudioMusicVolume::s_dataClass;
