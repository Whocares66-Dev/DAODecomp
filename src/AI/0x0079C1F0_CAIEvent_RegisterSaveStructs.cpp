#include <string.h>

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void* first;
    void* last;
    void* end;
    void* extra;
};
}

namespace Gff4 {
class RootedFile {
public:
    int AddTemplate(void* templateByValue);
};
}

typedef unsigned int ObjectId;

struct SaveTemplateBase {
    unsigned int id;
    int a;
    int b;
    int c;
    SaveTemplateBase() { memset(this, 0, sizeof(*this)); }
};

struct SaveTemplate : SaveTemplateBase {
    std::vector<void*> items;
    SaveTemplate(unsigned int tag) : items(0) { id = tag; }
};

class CAIEvent {
public:
    virtual ~CAIEvent();
    int dueDay;
    int dueMilliseconds;
    ObjectId callerId;
    ObjectId targetId;
    int kind;
    void* data;
    static void DefineSaveStruct(void* templ, Gff4::RootedFile* registry);
    static void DefineScriptEventSaveStruct(void* templ, Gff4::RootedFile* registry);
    static void RegisterSaveStructs(Gff4::RootedFile* registry);
    static unsigned int s_saveTemplateBase;
    static unsigned int s_saveTemplateScript;
};

// FUNCTION: 0x0079C1F0
void CAIEvent::RegisterSaveStructs(Gff4::RootedFile* registry)
{
    SaveTemplate a(0x53414245);
    DefineSaveStruct(&a, registry);
    s_saveTemplateBase = registry->AddTemplate(&a);
    SaveTemplate b(0x52435345);
    DefineScriptEventSaveStruct(&b, registry);
    s_saveTemplateScript = registry->AddTemplate(&b);
}
