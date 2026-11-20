// Candidate for 0x007EC600 SaveSchema::MakeSTO1Template.

#include <string.h>
namespace std {
template<class T> class vector;
template<> class vector<void*> {
public:
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
private:
    void* f[4];
};
}

namespace Gff4 {
struct FieldType {
    int v;
    FieldType(int x) : v(x) {}
    FieldType(const FieldType& x) : v(x.v) {}

};
struct TemplateHeader {
    int tag;
    int unk4;
    int unk8;
    int unkC;
    TemplateHeader() { memset(this, 0, sizeof(*this)); }
};
class Template {
public:
    TemplateHeader head;
    std::vector<void*> fields;
    Template() { head.tag = 0x314f5453; }
    void AddField(unsigned int id, FieldType typeWord);
    __forceinline void Add(unsigned int id, int type) { AddField(id, FieldType(type)); }
};
class RootedFile {
public:
    int AddTemplate(void* templateByValue);
};
}

namespace ListItemLocation {
void __cdecl AddSaveFieldsToSchema(void* tmpl, unsigned int listLabel, unsigned int unused);
}

class CCObject {
public:
    static void __cdecl SaveSchema_IdTagPosition(void* builder, int arg2);
    static void __cdecl SaveSchema_TemplateResRef(void* builder, int unused);
};

class SaveSchema {
public:
    static void AddObjectEventScriptField(void* builder, int unused);
    static unsigned int __cdecl MakeSTO1Template(void* schema);
};

// FUNCTION: 0x007EC600
unsigned int __cdecl SaveSchema::MakeSTO1Template(void* schema)
{
    Gff4::Template tmpl;
    CCObject::SaveSchema_IdTagPosition(&tmpl, (int)schema);
    CCObject::SaveSchema_TemplateResRef(&tmpl, (int)schema);
    AddObjectEventScriptField(&tmpl, (int)schema);
    tmpl.Add(0x3f16, 5);
    tmpl.Add(0x3f17, 5);
    tmpl.Add(0x3f18, 5);
    tmpl.Add(0x3f19, 5);
    tmpl.Add(0x3f1a, 0x80000004);
    tmpl.Add(0x3f1b, 0x80000004);
    ListItemLocation::AddSaveFieldsToSchema(&tmpl, (unsigned int)schema, 0x3f1c);
    return ((Gff4::RootedFile*)schema)->AddTemplate(&tmpl);
}




