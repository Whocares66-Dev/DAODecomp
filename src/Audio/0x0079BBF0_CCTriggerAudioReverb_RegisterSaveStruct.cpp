// Candidate for 0x0079BBF0 CCTriggerAudioReverb::RegisterSaveStruct.

namespace std {
template<class T>
struct vector {
    void* first; void* last; void* end; int pad;
    explicit vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
class RootedFile {
public:
    int AddTemplate(void* templateByValue);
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
