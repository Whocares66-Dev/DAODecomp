#include <string.h>
namespace std {
template<class T> class vector {
public:
    T* first;
    T* last;
    T* end;
    char alval;
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
class FieldType {
public:
    unsigned int value;
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& o) : value(o.value) {}
};

class Template {
public:
    unsigned int templateId;
    int fieldCount;
    int unk8;
    int unkC;
    std::vector<void*> fields;
    Template(int k) : fields((memset(&templateId, 0, 16), 0)) { templateId = k; }
    ~Template() throw() {}
    void AddField(unsigned int id, FieldType typeWord);
    __forceinline void AddFieldInline(unsigned int id, unsigned int v) { AddField(id, FieldType(v)); }
};

class RootedFile {
public:
    int AddTemplate(void* templateByValue);
};
}

extern unsigned int g_scriptVarTemplateSVI1;
extern unsigned int g_scriptVarTemplateSVF1;
extern unsigned int g_scriptVarTemplateSVS1;
extern unsigned int g_scriptVarTemplateSVO1;
extern unsigned int g_scriptVarTemplateSVR1;

class ScriptVariableTable {
public:
    static void DefineSaveStruct(void* builder, void* registry);
};

// FUNCTION: 0x007048D0
void ScriptVariableTable::DefineSaveStruct(void* builder, void* registry)
{
    Gff4::Template svi(0x31495653);
    svi.AddFieldInline(0x4269, 0xe);
    svi.AddFieldInline(0x426b, 5);
    g_scriptVarTemplateSVI1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svi);

    Gff4::Template svf(0x31465653);
    svf.AddFieldInline(0x4269, 0xe);
    svf.AddFieldInline(0x426b, 8);
    g_scriptVarTemplateSVF1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svf);

    Gff4::Template svs(0x31535653);
    svs.AddFieldInline(0x4269, 0xe);
    svs.AddFieldInline(0x426b, 0xe);
    g_scriptVarTemplateSVS1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svs);

    Gff4::Template svo(0x314f5653);
    svo.AddFieldInline(0x4269, 0xe);
    svo.AddFieldInline(0x426b, 4);
    g_scriptVarTemplateSVO1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svo);

    Gff4::Template svr(0x31525653);
    svr.AddFieldInline(0x4269, 0xe);
    svr.AddFieldInline(0x426b, 0xe);
    g_scriptVarTemplateSVR1 = ((Gff4::RootedFile*)registry)->AddTemplate(&svr);

    ((Gff4::Template*)builder)->AddFieldInline(0x4268, 0xa000ffff);
}
