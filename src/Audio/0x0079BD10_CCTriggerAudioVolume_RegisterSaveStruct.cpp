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
