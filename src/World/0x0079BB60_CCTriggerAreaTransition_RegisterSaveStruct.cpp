#include <windows.h>

namespace std {
template<class T>
struct vector {
    void* first; void* last; void* end;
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
    int unk1C;
    SaveFrame() : hdr(), v(0) { hdr.tag = 0x54415254; }
};

// FUNCTION: 0x0079BB60
void __cdecl CCTriggerAreaTransition::RegisterSaveStruct(void* registry)
{
    SaveFrame fr;
    CCTriggerAreaTransition::DefineSaveStruct(&fr.hdr, registry);
    CCTriggerAreaTransition::s_saveTemplate = ((Gff4::RootedFile*)registry)->AddTemplate(&fr.hdr);
}
