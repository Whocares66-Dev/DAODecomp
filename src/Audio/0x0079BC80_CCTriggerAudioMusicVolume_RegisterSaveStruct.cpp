#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#include "CCTriggerAudioMusicVolume.h"


// FUNCTION: 0x0079BC80
void __cdecl CCTriggerAudioMusicVolume::RegisterSaveStruct(void* registry)
{
    Gff4::Template fr(0x4d415254);
    CCTriggerAudioMusicVolume::DefineSaveStruct(&fr, registry);
    s_dataClass = ((Gff4::RootedFile*)registry)->AddTemplate(&fr);
}

