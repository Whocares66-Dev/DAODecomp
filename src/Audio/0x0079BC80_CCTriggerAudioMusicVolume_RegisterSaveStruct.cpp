namespace std {
template <class T>
class vector {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    T* first;
    T* last;
    T* end;
    unsigned char _Alval;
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
