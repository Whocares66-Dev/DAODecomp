#include <windows.h>

namespace std {
template<class T> struct vector {
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int a, b, c, d;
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

struct SaveFrame {
    SaveHeader hdr;
    std::vector<void*> v;
    SaveFrame() : hdr(), v(0) { hdr.tag = 0x50545254; }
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
