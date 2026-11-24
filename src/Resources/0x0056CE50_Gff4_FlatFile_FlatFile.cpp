void __cdecl operator delete(void*) throw();
#include "Gff4/Template.h"
namespace std {
template<> vector<Gff4::Template>::~vector() throw();

struct PointerAllocator : allocator<void*> {};
template<> class vector<void*, PointerAllocator> : public vector<void*> {
public:
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
template<class K, class V> struct map { ~map(); int pad[7]; };
template<class T> struct list { void _Tidy() throw(); ~list() throw() { _Tidy(); } int pad[4]; };
}
namespace Gff4 {

struct Holder { void* p; int c, d; int pad[4]; ~Holder() throw() { if (p) ::operator delete(p); p = 0; c = 0; d = 0; } };
class File { public: int pad0[7]; std::vector<Template> templates; std::vector<void*, std::PointerAllocator> a; ~File() throw() {} };
class FlatFile : public File { public:
 int pad1[2];
 std::list<int> b;
 Holder h;
 std::vector<void*, std::PointerAllocator> e;
 std::map<std::wstring, void*> m;
 ~FlatFile();
};
}
// FUNCTION: 0x0056CE50
Gff4::FlatFile::~FlatFile() {}





