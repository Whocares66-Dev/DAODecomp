namespace std {
template<class T> struct vector {
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    int _Pad;
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
class Template;

class File {
public:
    int unk0[7];
    std::vector<Template> templates;
    int DefineRootTemplate(void* templateByValue);
};

class RootedFile : public File {
public:
    int DefineRootTemplate(void* templateByValue);
    File* pendingTemplates;
};
}

using namespace Gff4;

// FUNCTION: 0x004DEAC0
int Gff4::RootedFile::DefineRootTemplate(void* templateByValue)
{
    if (pendingTemplates == 0) {
        pendingTemplates = new File(*this);
    }
    return pendingTemplates->DefineRootTemplate(templateByValue);
}
