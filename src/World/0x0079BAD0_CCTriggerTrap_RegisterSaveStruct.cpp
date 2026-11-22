#include <windows.h>
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)

struct SaveHeader {
    int tag;
    int f[3];
};

struct SaveFrame {
    SaveHeader hdr;
    std::vector<void*> v;
    SaveFrame() : hdr(), v(*static_cast<const std::vector<void*>*>(0)) { hdr.tag = 0x50545254; }
};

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
    SaveFrame fr;
    DefineSaveStruct(&fr.hdr, registry);
    s_saveTemplate = ((Gff4::RootedFile*)registry)->AddTemplate(&fr.hdr);
}

