#include <windows.h>
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#include "CCTriggerAreaTransition.h"


// FUNCTION: 0x0079BB60
void __cdecl CCTriggerAreaTransition::RegisterSaveStruct(void* registry)
{
    Gff4::Template fr(0x54415254);
    CCTriggerAreaTransition::DefineSaveStruct(&fr, registry);
    CCTriggerAreaTransition::s_saveTemplate = ((Gff4::RootedFile*)registry)->AddTemplate(&fr);
}
