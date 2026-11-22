// Candidate for 0x0079BBF0 CCTriggerAudioReverb::RegisterSaveStruct.

#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
namespace std {
// This specialization needs the size constructor used by the save buffer.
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

struct SaveHeader {
    int tag;
    int b, c, d;
};

struct SaveBuf {
    SaveHeader hdr;
    std::vector<void*> list;
    SaveBuf() : hdr(), list(0) { hdr.tag = 0x52415254; }
};

// FUNCTION: 0x0079BBF0
void __cdecl CCTriggerAudioReverb::RegisterSaveStruct(void* registry)
{
    SaveBuf buf;
    CCTriggerAudioReverb::DefineSaveStruct(&buf.hdr, registry);
    CCTriggerAudioReverb::s_dataClass = (void*)((Gff4::RootedFile*)registry)->AddTemplate(&buf.hdr);
}
