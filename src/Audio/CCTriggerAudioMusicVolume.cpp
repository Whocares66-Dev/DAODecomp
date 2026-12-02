#include "CResGFF.h"
#include "CCTriggerAudioMusicVolume.h"
#include "SoundManager.h"
#include "CClientExoApp.h"
#include "Gff4/RootedFile.h"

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

// From src/Audio/0x0079BC80_CCTriggerAudioMusicVolume_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BC80
void __cdecl CCTriggerAudioMusicVolume::RegisterSaveStruct(void *registry)
{
    Gff4::Template fr(0x4d415254);
    CCTriggerAudioMusicVolume::DefineSaveStruct(&fr, registry);
    s_dataClass = ((Gff4::RootedFile *)registry)->AddTemplate(&fr);
}

int CCTriggerAudioMusicVolume::s_dataClass;
