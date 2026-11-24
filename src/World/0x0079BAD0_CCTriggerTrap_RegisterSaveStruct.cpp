#include <windows.h>
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)

class CCTriggerTrap {
public:
    static void DefineSaveStruct(void* templ, void* registry);
    static int s_saveTemplate;
    static void RegisterSaveStruct(void* registry);
};

int CCTriggerTrap::s_saveTemplate;

// FUNCTION: 0x0079BAD0
void CCTriggerTrap::RegisterSaveStruct(void* registry)
{
    Gff4::Template t(0x50545254);
    DefineSaveStruct(&t, registry);
    s_saveTemplate = ((Gff4::RootedFile*)registry)->AddTemplate(&t);
}
