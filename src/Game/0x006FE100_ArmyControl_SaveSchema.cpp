#include <string.h>
namespace std {
template<class T> struct vector {
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    void* _Myfirst; void* _Mylast; void* _Myend; char _Alval;
};
}
namespace Gff4 {
class FieldType { public: unsigned int value; FieldType(unsigned int v):value(v){} FieldType(const FieldType& o):value(o.value){} };
class Template {
public:
    int kind, fieldCount, unk8, unkC;
    std::vector<void*> fields;
    Template(int k):fields((memset(&kind,0,16),0)) { kind=k; }
    ~Template() throw() {}
    void AddField(unsigned int id, FieldType typeWord);
    __forceinline void AddFieldInline(unsigned int id, unsigned int v) { AddField(id,FieldType(v)); }
};
class RootedFile { public: int AddTemplate(Template*); };
}
class ArmyInfo { public: static void* DefineSaveStruct(void*); };
class ArmyControl { public: static unsigned int __cdecl SaveSchema(Gff4::RootedFile*); };
// FUNCTION: 0x006FE100
unsigned int __cdecl ArmyControl::SaveSchema(Gff4::RootedFile* builder) {
    void* v=ArmyInfo::DefineSaveStruct(builder);
    Gff4::Template local(0x41415450);
    local.AddFieldInline(0x41c9,2);
    local.AddFieldInline(0x41ca,2);
    local.AddFieldInline(0x41cb,(unsigned int)v | 0xc0000000);
    return builder->AddTemplate(&local);
}
