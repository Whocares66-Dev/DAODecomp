#include <windows.h>
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#include "CCTriggerTrap.h"


int CCTriggerTrap::s_saveTemplate;

// FUNCTION: 0x0079BAD0
void CCTriggerTrap::RegisterSaveStruct(void* registry)
{
    Gff4::Template t(0x50545254);
    DefineSaveStruct(&t, registry);
    s_saveTemplate = ((Gff4::RootedFile*)registry)->AddTemplate(&t);
}
