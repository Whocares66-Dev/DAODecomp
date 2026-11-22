#include <windows.h>
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)

namespace std {
// The save frame uses the count constructor for this element type.
template<> struct vector<void*> {
    void** _Myfirst;
    void** _Mylast;
    void** _Myend;
    int _Pad;
    explicit vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class CCTriggerAreaTransition {
public:
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
    static void __cdecl RegisterSaveStruct(void* registry);
    static int s_saveTemplate;
};

struct SaveHeader {
    int tag;
    int f[3];
};

struct SaveFrame {
    SaveHeader hdr;
    std::vector<void*> v;
    SaveFrame() : hdr(), v(0) { hdr.tag = 0x54415254; }
};

// FUNCTION: 0x0079BB60
void __cdecl CCTriggerAreaTransition::RegisterSaveStruct(void* registry)
{
    SaveFrame fr;
    CCTriggerAreaTransition::DefineSaveStruct(&fr.hdr, registry);
    CCTriggerAreaTransition::s_saveTemplate = ((Gff4::RootedFile*)registry)->AddTemplate(&fr.hdr);
}
