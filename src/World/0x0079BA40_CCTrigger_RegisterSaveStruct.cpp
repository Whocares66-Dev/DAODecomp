// Candidate for 0x0079BA40 CCTrigger::RegisterSaveStruct.

#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
namespace std {
// The save buffer uses the size constructor for this pointer specialization.
template<> struct vector<void*> {
    void** _Myfirst;
    void** _Mylast;
    void** _Myend;
    int _Pad;
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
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
