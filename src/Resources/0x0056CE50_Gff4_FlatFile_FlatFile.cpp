namespace Gff4 { struct Template { int v[4]; }; }
namespace std {
struct wstring { int pad[7]; };
template<class T> struct vector {
 void _Tidy() throw();
 ~vector() throw() { _Tidy(); }
 void* first; void* last; void* end; int pad;
};
template<> struct vector<Gff4::Template> {
 ~vector() throw();
 void* first; void* last; void* end; int pad;
};
template<class K, class V> struct map { ~map(); int pad[7]; };
template<class T> struct list { void _Tidy() throw(); ~list() throw() { _Tidy(); } int pad[4]; };
}
void operator_delete(void* p) throw();
namespace Gff4 {
struct Holder { void* p; int c, d; int pad[4]; ~Holder() throw() { if (p) operator_delete(p); p = 0; c = 0; d = 0; } };
class File { public: int pad0[7]; std::vector<Template> templates; std::vector<void*> a; ~File() throw() {} };
class FlatFile : public File { public:
 int pad1[2];
 std::list<int> b;
 Holder h;
 std::vector<void*> e;
 std::map<std::wstring, void*> m;
 ~FlatFile();
};
}
// FUNCTION: 0x0056CE50
Gff4::FlatFile::~FlatFile() {}

