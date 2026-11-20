namespace Gff4 { class Template; }
namespace std {
template<class T> struct vector {
    vector(const vector& other);
    int pad[4];
};
template<> struct vector<void*> {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}
namespace Gff4 {
class TemplateArg {
public:
    unsigned int w[4];
    std::vector<Template> tail;
};
class File {
public:
    void* BuildTemplate(void* out, TemplateArg value);
    int AddBuiltTemplate(void* value);
    int AddTemplate(void* value);
};
}
// FUNCTION: 0x004DF230
int Gff4::File::AddTemplate(void* value)
{
    unsigned int buf[4];
    void* built = BuildTemplate(buf, *(const TemplateArg*)value);
    std::vector<void*> tmp;
    return AddBuiltTemplate(built);
}
