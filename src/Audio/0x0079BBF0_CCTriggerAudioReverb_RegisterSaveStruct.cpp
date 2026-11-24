// Candidate for 0x0079BBF0 CCTriggerAudioReverb::RegisterSaveStruct.

#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
class CCTrigger {
public:
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
    static void __cdecl RegisterSaveStruct(void* registry);
    static void* s_dataClass;
};

// FUNCTION: 0x0079BBF0
void __cdecl CCTriggerAudioReverb::RegisterSaveStruct(void* registry)
{
    Gff4::Template buf(0x52415254);
    CCTriggerAudioReverb::DefineSaveStruct(&buf, registry);
    CCTriggerAudioReverb::s_dataClass = (void*)((Gff4::RootedFile*)registry)->AddTemplate(&buf);
}
