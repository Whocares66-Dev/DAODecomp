#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)

class CCTriggerAudioMusicVolume {
public:
    static void* s_dataClass;
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
    static void __cdecl RegisterSaveStruct(void* registry);
};

// FUNCTION: 0x0079BC80
void __cdecl CCTriggerAudioMusicVolume::RegisterSaveStruct(void* registry)
{
    Gff4::Template fr(0x4d415254);
    CCTriggerAudioMusicVolume::DefineSaveStruct(&fr, registry);
    s_dataClass = (void*)((Gff4::RootedFile*)registry)->AddTemplate(&fr);
}

