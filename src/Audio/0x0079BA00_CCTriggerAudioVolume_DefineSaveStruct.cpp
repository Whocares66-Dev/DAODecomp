#include "Gff4/Template.h"
#include "CCSoundObject.h"
#include "CCTriggerAudioVolume.h"





// FUNCTION: 0x0079BA00
void __cdecl CCTriggerAudioVolume::DefineSaveStruct(void* templ, void* registry)
{
    CCTriggerAudioReverb::DefineSaveStruct(templ, registry);
    ((Gff4::Template*)templ)->AddField(0x3eef, Gff4::FieldType(CCSoundObject::SaveTemplate(registry) | 0xc0000000));
}
