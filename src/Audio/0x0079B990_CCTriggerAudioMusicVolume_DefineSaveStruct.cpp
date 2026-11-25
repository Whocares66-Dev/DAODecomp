#include "Gff4/Template.h"
#include "CCTriggerAudioMusicVolume.h"




// FUNCTION: 0x0079B990
void __cdecl CCTriggerAudioMusicVolume::DefineSaveStruct(void* templ, void* registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    ((Gff4::Template*)templ)->AddField(0x3ef1, Gff4::FieldType(5));
    ((Gff4::Template*)templ)->AddField(0x3ef2, Gff4::FieldType(5));
    ((Gff4::Template*)templ)->AddField(0x3ef3, Gff4::FieldType(8));
    ((Gff4::Template*)templ)->AddField(0x3ef4, Gff4::FieldType(8));
}
