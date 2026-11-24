// Candidate for 0x0079BBF0 CCTriggerAudioReverb::RegisterSaveStruct.

#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#include "CCTriggerAudioReverb.h"


// FUNCTION: 0x0079BBF0
void __cdecl CCTriggerAudioReverb::RegisterSaveStruct(void* registry)
{
    Gff4::Template buf(0x52415254);
    CCTriggerAudioReverb::DefineSaveStruct(&buf, registry);
    CCTriggerAudioReverb::s_dataClass = ((Gff4::RootedFile*)registry)->AddTemplate(&buf);
}
