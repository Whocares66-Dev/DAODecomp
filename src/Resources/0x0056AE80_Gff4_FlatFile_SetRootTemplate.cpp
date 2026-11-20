namespace std {
template<class T> struct vector { vector() {} vector(const vector&); void _Tidy() throw(); ~vector() { _Tidy(); } void* first; void* last; void* end; int pad; };
}
namespace Gff4 {
struct Template { int a,b,c,d; std::vector<Template> fields; };
class File { public: void* MakeAlignedStruct(void* out, Template args); int Reset(void* view); };
class FlatFile { public: unsigned int SetRootTemplate(void* tmpl); };
}
// FUNCTION: 0x0056AE80
unsigned int Gff4::FlatFile::SetRootTemplate(void* tmpl) {
    int out[4];
    void* view = ((Gff4::File*)this)->MakeAlignedStruct(out, *(Gff4::Template*)tmpl);
    std::vector<void*> local;
    return ((Gff4::File*)this)->Reset(view);
}
