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
    struct RootedFile {
        int AddTemplate(void* templateByValue);
    };
    struct Hdr {
        unsigned tag;
        int a, b, c;
        Hdr() { memset(this, 0, 16); }
    };
    struct Tmpl : Hdr {
        std::vector<void*> v;
        Tmpl(unsigned t) : v(0) { tag = t; }
    };
    int DefineSaveprofileAchievementStruct(RootedFile* file);
    void DefineSaveprofileAchievementStructFields(void* builder, void* file);
};

// FUNCTION: 0x00489160
int Gff4::DefineSaveprofileAchievementStruct(RootedFile* file)
{
    Tmpl t(0x56484341);
    DefineSaveprofileAchievementStructFields(&t, file);
    return file->AddTemplate(&t);
}
