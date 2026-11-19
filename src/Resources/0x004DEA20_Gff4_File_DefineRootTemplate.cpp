#include <windows.h>

namespace std {
template<class T> struct vector {
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    int _Pad;
    vector() {}
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {

struct ArgList {
    int pad[4];
    ArgList(const ArgList& other);
};

struct TemplateArg {
    unsigned int v[4];
    ArgList list;
};

class File {
public:
    int DefineRootTemplate(const TemplateArg& templateByValue);
    void* BuildTemplate(void* out, TemplateArg templateByValue);
    int SetRootTemplate(void* templateByValue);
    char pad0[0x1c];
    std::vector<void*> templates;
};
}

// FUNCTION: 0x004DEA20
int Gff4::File::DefineRootTemplate(const TemplateArg& templateByValue)
{
    int out[4];
    void* t = BuildTemplate(out, templateByValue);
    std::vector<void*> local_1c;
    return SetRootTemplate(t);
}
