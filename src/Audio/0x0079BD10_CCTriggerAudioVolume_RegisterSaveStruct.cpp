#include "Gff4/RootedFile.h"

class CCTriggerAudioVolume {
public:
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
    static void* s_dataClass;
    static void __cdecl RegisterSaveStruct(void* registry);
};

// FUNCTION: 0x0079BD10
void __cdecl CCTriggerAudioVolume::RegisterSaveStruct(void* registry)
{
    Gff4::Template buf(0x56415254);
    CCTriggerAudioVolume::DefineSaveStruct(&buf, registry);
    CCTriggerAudioVolume::s_dataClass = (void*)((Gff4::RootedFile*)registry)->AddTemplate(&buf);
}
