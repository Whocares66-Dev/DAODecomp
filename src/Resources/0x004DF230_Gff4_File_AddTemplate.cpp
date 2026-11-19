namespace std {
template<class T>
struct vector {
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    int _Pad;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {

class TemplateTail {
public:
    unsigned int t[4];
    TemplateTail(const TemplateTail& other);
};

class Template {
public:
    unsigned int w[4];
    TemplateTail tail;
};

class File {
public:
    void* BuildTemplate(void* out, Template value);
    int AddBuiltTemplate(void* templateByValue);
    int AddTemplate(void* templateByValue);
    char pad0[0x1c];
    std::vector<void*> templates;
};
}

// FUNCTION: 0x004DF230
int Gff4::File::AddTemplate(void* templateByValue)
{
    const Gff4::Template* src = (const Gff4::Template*)templateByValue;
    unsigned int buf[4];
    void* built = BuildTemplate(buf, *src);
    std::vector<void*> tmp;
    return AddBuiltTemplate(built);
}
