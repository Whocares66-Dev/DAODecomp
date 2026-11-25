#include "Gff4/Template.h"
#include "CCTriggerAudioReverb.h"
// Candidate for 0x0079B960 CCTriggerAudioReverb::DefineSaveStruct.





// FUNCTION: 0x0079B960
void CCTriggerAudioReverb::DefineSaveStruct(void* templ, void* registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    ((Gff4::Template*)templ)->AddField(0x3eec, Gff4::FieldType(0xe));
}
