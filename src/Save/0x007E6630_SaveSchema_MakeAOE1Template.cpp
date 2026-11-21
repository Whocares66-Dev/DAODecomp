// Candidate for 0x007E6630 SaveSchema::MakeAOE1Template.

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
    Template() { head.tag = 0x31454f41; }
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
    static void __cdecl SaveSchema_Orientation(void* builder, int unused);
};

class SaveSchema {
public:
    static void AddObjectEventScriptField(void* builder, int unused);
    static unsigned int __cdecl MakeAOE1Template(void* schema);
};

// FUNCTION: 0x007E6630
unsigned int __cdecl SaveSchema::MakeAOE1Template(void* schema)
{
    Gff4::Template tmpl;
    CCObject::SaveSchema_IdTagPosition(&tmpl, (int)schema);
    CCObject::SaveSchema_Orientation(&tmpl, (int)schema);
    AddObjectEventScriptField(&tmpl, (int)schema);
    tmpl.Add(0x40db, 5);
    tmpl.Add(0x40dc, 0);
    tmpl.Add(0x40dd, 8);
    tmpl.Add(0x40de, 8);
    tmpl.Add(0x40df, 8);
    tmpl.Add(0x40e0, 5);
    tmpl.Add(0x40e1, 4);
    tmpl.Add(0x40e2, 0);
    tmpl.Add(0x40e3, 0);
    tmpl.Add(0x416e, 5);
    tmpl.Add(0x416f, 5);
    tmpl.Add(0x4170, 0);
    return ((Gff4::RootedFile*)schema)->AddTemplate(&tmpl);
}




