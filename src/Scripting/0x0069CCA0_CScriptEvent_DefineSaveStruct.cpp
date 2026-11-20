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
class FieldType {
public:
    unsigned int value;
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& o) : value(o.value) {}
};
class Template {
public:
    int kind, fieldCount, unk8, unkC;
    std::vector<void*> fields;
    Template(int k) : fields((memset(&kind, 0, 16), 0)) { kind = k; }
    ~Template() throw() {}
    void AddField(unsigned int id, FieldType typeWord);
    __forceinline void AddFieldInline(unsigned int id, unsigned int v) { AddField(id, FieldType(v)); }
};
class RootedFile { public: int AddTemplate(Template* t); };
}
class CDataArrays { public: static unsigned int DefineSaveStruct(void* context); };
class CScriptEvent : public CDataArrays { public: static unsigned int DefineSaveStruct(void* context); };
// FUNCTION: 0x0069CCA0
unsigned int CScriptEvent::DefineSaveStruct(void* context)
{
    unsigned int r = CDataArrays::DefineSaveStruct(context);
    Gff4::Template local(0x31454353);
    local.AddFieldInline(0x411e, 5);
    local.AddFieldInline(0x411f, 4);
    local.AddFieldInline(0x4120, 4);
    local.AddFieldInline(0x4122, 0xe);
    local.AddFieldInline(0x4123, 0x8000000e);
    local.AddFieldInline(0x4121, r | 0x40000000);
    return ((Gff4::RootedFile*)context)->AddTemplate(&local);
}
