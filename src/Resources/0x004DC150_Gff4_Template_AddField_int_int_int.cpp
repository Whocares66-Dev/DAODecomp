namespace Input {
struct Binding { int a; int b; int c; };
}

namespace std {
template<class T> struct vector {
    void* unk0;
    T* first;
    T* last;
    void push_back(const T& v);
};
}

namespace Gff4 {
class Template {
public:
    unsigned int templateId;   // +0x0
    int fieldCount;            // +0x4
    int unk8;                  // +0x8
    int unkC;                  // +0xc
    std::vector<Input::Binding> fields; // +0x10
    void AddField(int a, int b, int c);
};
}

// FUNCTION: 0x004DC150
void Gff4::Template::AddField(int a, int b, int c)
{
    Input::Binding bd = Input::Binding();
    bd.a = a;
    bd.b = b;
    bd.c = c;
    std::vector<Input::Binding>* v = &fields;
    v->push_back(bd);
    Input::Binding* p = v->first;
    fieldCount = (p == 0) ? 0 : ((int)v->last - (int)p) / 12;
}
