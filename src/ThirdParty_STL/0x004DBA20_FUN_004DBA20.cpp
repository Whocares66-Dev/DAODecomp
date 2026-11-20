#define vector vector_impl
#include <vector>
#undef vector
#include <algorithm>
namespace Gff4 { struct Template { int unk[8]; bool operator==(const Template&) const; }; }
namespace std {
template<class T> class vector {
public:
 int unk0; T* first; T* last; T* endStorage;
 int FUN_004DBA20(T* entry);
};
}
// Finds the index of a matching template, or returns -1.
// FUNCTION: 0x004DBA20
int std::vector<Gff4::Template>::FUN_004DBA20(Gff4::Template* entry) {
 std::vector_impl<Gff4::Template>* v = reinterpret_cast<std::vector_impl<Gff4::Template>*>(this);
 std::vector_impl<Gff4::Template>::iterator it = std::find(v->begin(), v->end(), *entry);
 if (it == v->end()) return -1;
 return it - v->begin();
}
