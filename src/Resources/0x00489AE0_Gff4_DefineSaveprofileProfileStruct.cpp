#include <string.h>
namespace std {
template <class T>
struct vector {
    int pad[4];
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

struct Gff4 {
    struct Hdr {
        unsigned int id;
        int a, b, c;
        Hdr() { memset(this, 0, 16); }
    };
    struct FieldType {
        unsigned int v;
        __forceinline FieldType(unsigned int x) : v(x) {}
        __forceinline FieldType(FieldType& o) : v(o.v) {}
    };
    struct Template {
        Hdr h;
        std::vector<void*> fields;
        Template(unsigned int i) : fields(0) { h.id = i; }
        void AddField(unsigned int id, FieldType type);
    };
    static __forceinline void Add(Template& t, unsigned id, unsigned v) { t.AddField(id, FieldType(v)); }
    struct RootedFile {
        int AddTemplate(Template* templateByValue);
    };
    void DefineSaveprofileProfileStructFields(Template* builder, void* file);
    int DefineSaveprofileAddinTokenStruct(void* file);
    int DefineSaveprofileAchievementStruct(RootedFile* file);
    int DefineSaveprofileProfileStruct(void* file);
};

// FUNCTION: 0x00489AE0
int Gff4::DefineSaveprofileProfileStruct(void* file)
{
    unsigned int tok = DefineSaveprofileAddinTokenStruct(file);
    unsigned int ach = DefineSaveprofileAchievementStruct((RootedFile*)file);
    Template t(0x464f5250);
    DefineSaveprofileProfileStructFields(&t, file);
    Add(t, 0x6596, ach | 0xc0000000);
    Add(t, 0x65ff, tok | 0xc0000000);
    return ((RootedFile*)file)->AddTemplate(&t);
}

