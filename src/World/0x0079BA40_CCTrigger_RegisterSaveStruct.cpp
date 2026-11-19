// Candidate for 0x0079BA40 CCTrigger::RegisterSaveStruct.

namespace std {
template <class T>
class vector {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void* first;
    void* last;
    void* end;
    void* proxy;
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
    static void* s_saveTemplate;
    static void DefineSaveStruct(void* templ, void* registry);
    static void RegisterSaveStruct(void* registry);
};

struct SaveHeader {
    int tag;
    int f[3];
};

struct SaveBlock {
    SaveHeader hdr;
    std::vector<void*> v;
    SaveBlock() : hdr(), v(0) { hdr.tag = 0x52475254; }
};

// FUNCTION: 0x0079BA40
void CCTrigger::RegisterSaveStruct(void* registry)
{
    SaveBlock b;
    DefineSaveStruct(&b.hdr, registry);
    s_saveTemplate = (void*)((Gff4::RootedFile*)registry)->AddTemplate(&b.hdr);
}
