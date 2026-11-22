#include "Gff4/RootedFile.h"

namespace std {
// This element specialization uses the count constructor at its call site.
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
    int b, c, d;
};

struct SaveBuf {
    SaveHeader hdr;
    std::vector<void*> list;
    SaveBuf() : hdr(), list(0) { hdr.tag = 0x56415254; }
};

class CCTriggerAudioVolume {
public:
    static void __cdecl DefineSaveStruct(void* templ, void* registry);
    static void* s_dataClass;
    static void __cdecl RegisterSaveStruct(void* registry);
};

// FUNCTION: 0x0079BD10
void __cdecl CCTriggerAudioVolume::RegisterSaveStruct(void* registry)
{
    SaveBuf buf;
    CCTriggerAudioVolume::DefineSaveStruct(&buf.hdr, registry);
    CCTriggerAudioVolume::s_dataClass = (void*)((Gff4::RootedFile*)registry)->AddTemplate(&buf.hdr);
}
