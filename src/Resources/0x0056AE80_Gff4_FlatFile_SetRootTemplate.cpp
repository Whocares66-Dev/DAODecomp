namespace std {
template <class T>
struct vector {
    vector() {}
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void* first;
    void* last;
    void* end;
    int pad;
};
}

namespace Gff4 {

struct FieldList {
    FieldList(const FieldList& o);
    void* first;
    void* last;
    void* end;
    int pad;
};

struct TemplateArgs {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int count;
    FieldList fields;
};

struct OutBuf {
    int v[4];
};

class File {
public:
    void* MakeAlignedStruct(void* out, TemplateArgs args);
    int Reset(void* templateView);
};

class FlatFile {
public:
    unsigned int SetRootTemplate(void* tmpl);
};
}

// FUNCTION: 0x0056AE80
unsigned int Gff4::FlatFile::SetRootTemplate(void* tmpl)
{
    OutBuf out;
    void* view = ((Gff4::File*)this)->MakeAlignedStruct(&out, *(TemplateArgs*)tmpl);
    std::vector<void*> local;
    return ((Gff4::File*)this)->Reset(view);
}
