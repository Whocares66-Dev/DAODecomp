// Candidate for 0x0079BA40 CCTrigger::RegisterSaveStruct.

#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#include "CCTrigger.h"

// FUNCTION: 0x0079BA40
void CCTrigger::RegisterSaveStruct(void* registry)
{
    Gff4::Template b(0x52475254);
    DefineSaveStruct(&b, registry);
    s_saveTemplate = ((Gff4::RootedFile*)registry)->AddTemplate(&b);
}
