// Candidate for 0x0079BA40 CCTrigger::RegisterSaveStruct.

#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
class CCTrigger {
public:
    static void* s_saveTemplate;
    static void DefineSaveStruct(void* templ, void* registry);
    static void RegisterSaveStruct(void* registry);
};

// FUNCTION: 0x0079BA40
void CCTrigger::RegisterSaveStruct(void* registry)
{
    Gff4::Template b(0x52475254);
    DefineSaveStruct(&b, registry);
    s_saveTemplate = (void*)((Gff4::RootedFile*)registry)->AddTemplate(&b);
}
