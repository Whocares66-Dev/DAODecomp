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

struct SaveHeader {
    int tag;
    int f[3];
};

class CCTriggerAudioMusicVolume {
public:
    static void* s_dataClass;
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
    static void __cdecl RegisterSaveStruct(void* registry);
};

struct SaveFrame {
    SaveHeader hdr;
    std::vector<void*> v;
    SaveFrame() : hdr(), v(0) { hdr.tag = 0x4d415254; }
};

// FUNCTION: 0x0079BC80
void __cdecl CCTriggerAudioMusicVolume::RegisterSaveStruct(void* registry)
{
    SaveFrame fr;
    CCTriggerAudioMusicVolume::DefineSaveStruct(&fr.hdr, registry);
    s_dataClass = (void*)((Gff4::RootedFile*)registry)->AddTemplate(&fr.hdr);
}

